#include "graph_maintenance.h"

void register_nodes(DiGraph& D, std::vector<NodeDescription> const &nodes){
    for(NodeDescription nd : nodes){
        if(nd.position_information_valid){
            D.add_node_carelessly(nd.id, nd.x_pos, nd.y_pos);
        }   
        else{
            D.add_node_carelessly(nd.id);
        }
    }
}

void register_edges(DiGraph& D, std::vector<std::pair<std::int32_t, std::int32_t>> const &edges){
    for(auto edge : edges){
        D.add_edge(edge.first, edge.second);
    }
}

void register_edges_parallel(DiGraph& D, std::vector<std::pair<std::int32_t, std::int32_t>> const &edges){
    /*
     * Parallelisierungsstrategie und Deadlock-Vermeidung:
     * 
     * PROBLEM: 
     * Beim Hinzufügen einer Kante (u -> v) müssen wir sowohl den Quellknoten u
     * (für out_edges) als auch den Zielknoten v (für in_edges) sperren. Wenn zwei Threads
     * gleichzeitig die Kanten (u -> v) und (v -> u) hinzufügen wollen, kann ein Deadlock
     * entstehen:
     *   - Thread 1 sperrt u, wartet auf v
     *   - Thread 2 sperrt v, wartet auf u
     * 
     * Deshalb: Konsistente Lock-Reihenfolge durch Sortierung nach Knoten-IDs
     * Wir sperren immer zuerst den Knoten mit kleinern ID, dann den mit der größerer ID.
     * Dies garantiert, dass alle Threads Locks in derselben globalen Reihenfolge anfordern,
     * wodurch keine zyklischen Warteabhängigkeiten mehr.
     * 
     * wenn Self-loops (u -> u):
     * Wenn Quelle und Ziel identisch sind, sperren wir den Lock nur einmal.
     *
     */
    
    #pragma omp parallel for schedule(dynamic)
    for(auto edge : edges){
        std::int32_t source_id = edge.first;
        std::int32_t target_id = edge.second;
        
        // Hole Zeiger auf die beiden beteiligten Knoten
        Node* source_ptr = D.get_node_by_id(source_id);
        Node* target_ptr = D.get_node_by_id(target_id);
        
        // Deadlock-Vermeidung durch eine konsistente Lock-Reihenfolge
        if(source_id == target_id){
            // Self-loop, nr ein Lock benötigt
            omp_set_lock(&(source_ptr->lck));
            
            // Füge Kante hinzu in out_edges als auch in_edges
            source_ptr->out_edges.push_back(target_ptr);
            source_ptr->in_edges.push_back(source_ptr);
            
            omp_unset_lock(&(source_ptr->lck));
        }
        else if(source_id < target_id){
            // erst source, dann target
            omp_set_lock(&(source_ptr->lck));
            omp_set_lock(&(target_ptr->lck));
            
            // Füge Kante hinzu
            source_ptr->out_edges.push_back(target_ptr);
            target_ptr->in_edges.push_back(source_ptr);
            
            // Locks in umgekehrter Reihenfolge freigeben
            omp_unset_lock(&(target_ptr->lck));
            omp_unset_lock(&(source_ptr->lck));
        }
        else{
            // Vertauschte Reihenfolge: erst target (kleinere ID), dann source
            omp_set_lock(&(target_ptr->lck));
            omp_set_lock(&(source_ptr->lck));
            
            // Füge Kante hinzu
            source_ptr->out_edges.push_back(target_ptr);
            target_ptr->in_edges.push_back(source_ptr);
            
            // Locks in umgekehrter Reihenfolge freigeben
            omp_unset_lock(&(source_ptr->lck));
            omp_unset_lock(&(target_ptr->lck));
        }
    }
}


void delete_nodes(DiGraph& D, std::vector<std::int32_t> const &nodes){
    for(auto node_id: nodes){
        Node* node_ptr = D.get_node_by_id(node_id);
        // Löschen der outgoing edges
        for(auto target_ptr : node_ptr->out_edges){
            // Die incoming edges vom Knoten löschen
            for (std::vector<Node*>::iterator it = target_ptr->in_edges.begin(); it != target_ptr->in_edges.end(); ){
                if (*it == node_ptr)
                    it = target_ptr->in_edges.erase(it);
                else
                    ++it;
            }
        }
        // incoming edges löschen
        for(auto source_ptr : node_ptr->in_edges){
            for (std::vector<Node*>::iterator it = source_ptr->out_edges.begin(); it != source_ptr->out_edges.end(); ){
                if (*it == node_ptr)
                    it = source_ptr->out_edges.erase(it);
                else
                    ++it;
            }
        }
        // Knoten löschen
        D.node_map.erase(node_id);
        delete node_ptr;
    }
}

void delete_nodes_parallel(DiGraph& D, std::vector<std::int32_t> const &nodes){
    /*
     * Parallelisierungsstrategie und Deadlock-Vermeidung für Knotenlöschung:
     * 
     * Die Funktion hat drei Teile:
     * 1. Löschen aller ausgehenden Kanten (out_edges) der zu löschenden Knoten
     * 2. Löschen aller eingehenden Kanten (in_edges) der zu löschenden Knoten
     * 3. Löschen der Knoten aus der node_map und Freigabe des Speichers
     * 
     * Deadlock vermeiden:
     * Das Hauptproblem ist, dass beim Löschen von Kanten immer ZWEI Knoten betroffen sind:
     * - der zu löschende Knoten dessen Kanten wir entfernen
     * - Der Nachbarknoten,aus dessen Kantenliste wir Referenzen entfernen
     * 
     * - zuerst den Knoten mit der kleineren ID sperren, dann den mit der größeren ID
     * Bei Self-loops (Kante von einem Knoten zu sich selbst) wird nur ein Lock benötigt
     * 
     */
    
    // Teil 1: Lösche alle ausgehenden Kanten (out_edges) der zu löschenden Knoten
    #pragma omp parallel for schedule(dynamic)
    for(auto node_id : nodes){
        Node* node_ptr = D.get_node_by_id(node_id);
        
        // Iteriere über alle ausgehenden Kanten dieses Knotens
        for(auto target_ptr : node_ptr->out_edges){
            std::int32_t target_id = target_ptr->get_id();
            
            // Deadlock-Vermeidung: konsistente Lock-Reihenfolge
            if(node_id == target_id){
                // Self-loop: nur einen Lock benötigt
                omp_set_lock(&(node_ptr->lck));
                
                // Entferne die eingehende Kante vom Zielknoten (hier sich selbst)
                for(std::vector<Node*>::iterator it = target_ptr->in_edges.begin(); 
                    it != target_ptr->in_edges.end(); ){
                    if(*it == node_ptr)
                        it = target_ptr->in_edges.erase(it);
                    else
                        ++it;
                }
                
                omp_unset_lock(&(node_ptr->lck));
            }
            else if(node_id < target_id){


                // Normale Reihenfolge: erst node, dann target
                omp_set_lock(&(node_ptr->lck));
                omp_set_lock(&(target_ptr->lck));
                
                // Entferne eingehende Kante vom Zielknoten
                for(std::vector<Node*>::iterator it = target_ptr->in_edges.begin(); 
                    it != target_ptr->in_edges.end(); ){
                    if(*it == node_ptr)
                        it = target_ptr->in_edges.erase(it);
                    else
                        ++it;
                }
                
                omp_unset_lock(&(target_ptr->lck));
                omp_unset_lock(&(node_ptr->lck));
            }
            else{
                // Vertauschte Reihenfolge: erst target (kleinere ID), dann node
                omp_set_lock(&(target_ptr->lck));
                omp_set_lock(&(node_ptr->lck));
                
                // Entferne die eingehende Kante vom Zielknoten
                for(std::vector<Node*>::iterator it = target_ptr->in_edges.begin(); 
                    it != target_ptr->in_edges.end(); ){
                    if(*it == node_ptr)
                        it = target_ptr->in_edges.erase(it);
                    else
                        ++it;
                }
                
                omp_unset_lock(&(node_ptr->lck));
                omp_unset_lock(&(target_ptr->lck));
            }
        }
    }
    
    // Teil 2: Lösche alle eingehenden Kanten (in_edges) der zu löschenden Knoten
    #pragma omp parallel for schedule(dynamic)
    for(auto node_id : nodes){
        Node* node_ptr = D.get_node_by_id(node_id);
        
        // Iteriere über alle eingehenden Kanten dieses Knotens
        for(auto source_ptr : node_ptr->in_edges){
            std::int32_t source_id = source_ptr->get_id();
            
            // Deadlock-Vermeidung: konsistente Lock-Reihenfolge
            if(node_id == source_id){
                // Self-loop: nur einen Lock benötigt (wie Teil 1)
                omp_set_lock(&(node_ptr->lck));

                
                // Entferne die ausgehende Kante vom Quellknoten (hier: sich selbst)
                for(std::vector<Node*>::iterator it = source_ptr->out_edges.begin(); 
                    it != source_ptr->out_edges.end(); ){
                    if(*it == node_ptr)
                        it = source_ptr->out_edges.erase(it);
                    else
                        ++it;
                }
                
                omp_unset_lock(&(node_ptr->lck));
            }
            else if(source_id < node_id){

                // erst source, dann node
                omp_set_lock(&(source_ptr->lck));
                omp_set_lock(&(node_ptr->lck));
                
                // Entferne die ausgehende Kante vom source knoten
                for(std::vector<Node*>::iterator it = source_ptr->out_edges.begin(); 
                    it != source_ptr->out_edges.end(); ){
                    if(*it == node_ptr)
                        it = source_ptr->out_edges.erase(it);
                    else
                        ++it;
                }
                
                omp_unset_lock(&(node_ptr->lck));
                omp_unset_lock(&(source_ptr->lck));
            }
            else{
                // Vertauschte Reihenfolge: erst node (kleinere ID), dann source
                omp_set_lock(&(node_ptr->lck));
                omp_set_lock(&(source_ptr->lck));
                
                // Entferne die ausgehende Kante vom Quellknoten
                for(std::vector<Node*>::iterator it = source_ptr->out_edges.begin(); 
                    it != source_ptr->out_edges.end(); ){
                    if(*it == node_ptr)
                        it = source_ptr->out_edges.erase(it);
                    else
                        ++it;
                }
                
                omp_unset_lock(&(source_ptr->lck));
                omp_unset_lock(&(node_ptr->lck));
            }
        }
    }
    
    // Teil 3: Lösche Knoten aus node_map und gebe Speicher frei
    // Diese Phase wird nicht parallelisiert, da:
    // - Aufgabenstellung sagt explizit, node_map darf man sequenziell anpassen
    // - std::unordered_map::erase ist nicht thread-safe
    
    #pragma omp parallel for schedule(dynamic)
    for(auto node_id : nodes){
        Node* node_ptr = D.get_node_by_id(node_id);
        
        // Speicher freigeben (thread-safe, da jeder Thread unterschiedliche Pointer freigibt)
        delete node_ptr;
    }
    
    // node_map sequenziell aufräumen (wie in der Aufgabenstellung erlaubt)
    for(auto node_id : nodes){
        D.node_map.erase(node_id);
    }
}