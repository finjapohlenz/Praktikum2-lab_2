#include "DiGraph.h"
#include "Matrix.h"
#include <stdexcept>
#include <iostream>
#include <fstream>


DiGraph::DiGraph(){
    next_free_node_id = 0;
    omp_init_lock(&lck);
}

DiGraph::~DiGraph(){
    for(auto pair: node_map){
        delete pair.second;
    }
    omp_destroy_lock(&lck);
}

std::int32_t DiGraph::get_node_count() const{
    return node_map.size();
}

Node* DiGraph::add_node(){
    std::int32_t new_node_id = next_free_node_id;
    next_free_node_id++;
    return add_node_carelessly(new_node_id);
}

Node* DiGraph::add_node(double pos_x, double pos_y){
    std::int32_t new_node_id = next_free_node_id;
    next_free_node_id++;
    return add_node_carelessly(new_node_id, pos_x, pos_y);
}

Node* DiGraph::add_node_carelessly(std::int32_t new_node_id){
    Node* node_ptr = new Node(new_node_id, 0, 0);
    node_map[new_node_id] = node_ptr;
    return node_ptr;
}

Node* DiGraph::add_node_carelessly(std::int32_t new_node_id, double x_pos, double y_pos){
    Node* node_ptr = new Node(new_node_id, x_pos, y_pos);
    node_map[new_node_id] = node_ptr;
    return node_ptr;
}

void DiGraph::set_next_free_node_id(std::int32_t value){
    next_free_node_id = value;
}

Node* DiGraph::get_node_by_id(std::int32_t node_id) const {
    auto pos = node_map.find(node_id);
    if ( pos != node_map.end()){
        return pos->second;
    }
    throw std::invalid_argument("NodeID not found : " + std::to_string(node_id));
}

void DiGraph::add_edge(std::int32_t source_id, std::int32_t target_id){
    Node* source_ptr = get_node_by_id(source_id);
    Node* target_ptr = get_node_by_id(target_id);
    source_ptr->add_out_edge(target_ptr);
    target_ptr->add_in_edge(source_ptr);
}

void DiGraph::export_to_dot_file(std::string file_path) const {
    std::ofstream file_stream;
    file_stream.open(file_path);
    file_stream << "digraph {\n";

    // export node information
    for(auto node_pair : node_map){
        file_stream << "\t" << node_pair.first << " [color=" << node_pair.second->plot_color << ", pos=\"" << node_pair.second->x_pos << "," << node_pair.second->y_pos << "!\"" << "];" << std::endl;
    }

    // export edge information
    for(auto node_pair : node_map){
        for(auto out_edge_target_ptr : node_pair.second->get_out_edges()){
            file_stream << "\t" << node_pair.first << " -> " << out_edge_target_ptr->get_id() << ";\n";
        }
    }
    file_stream << "}\n";
    file_stream.close();
}

void DiGraph::export_to_dot_file(std::string file_path, std::map<std::string, std::vector<std::pair<std::int32_t, std::int32_t>>>& color_edges) const {
    std::ofstream file_stream;
    file_stream.open(file_path);
    file_stream << "digraph {\n";
    // export node information
    for(auto node_pair : node_map){
        file_stream << "\t" << node_pair.first << " [color=" << node_pair.second->plot_color << ", pos=\"" << node_pair.second->x_pos << "," << node_pair.second->y_pos << "!\"" << "];" << std::endl;
    }

    // export edge information
    for(auto node_pair : node_map){
        for(auto out_edge_target_ptr : node_pair.second->get_out_edges()){
            // retrieve color
            bool found_color = false;
            for(auto entry : color_edges){
                auto color = entry.first;
                for(auto colored_edge : entry.second){
                    if((colored_edge.first == node_pair.first) && (colored_edge.second == out_edge_target_ptr->get_id())){
                        file_stream << "\t" << node_pair.first << " -> " << out_edge_target_ptr->get_id() << "[color=" << color << "];\n";            
                        found_color = true;
                    }
                }
                if(found_color){
                    break;
                }
            }

            if(!found_color){
                // export default color
                file_stream << "\t" << node_pair.first << " -> " << out_edge_target_ptr->get_id() << ";\n";
            }
        }
    }
    file_stream << "}\n";
    file_stream.close();
}


Matrix<bool> DiGraph::get_adjacency_matrix_from_graph() const {
    std::int32_t max_node_id = 0;
    for(auto pair: node_map){
        if(pair.first > max_node_id){
            max_node_id = pair.first;
        }
    }
    auto adj_mat_dim = max_node_id + 1;
    Matrix<bool> adj_matrix(adj_mat_dim, adj_mat_dim);

    for(auto pair: node_map){
        for(auto target_ptr : pair.second->get_out_edges()){
            adj_matrix.set_content(pair.first, target_ptr->get_id(), true);
        }
    }
    return adj_matrix;
}

std::vector<Node*> DiGraph::get_nodes() const{
    std::vector<Node*> nodes;
    nodes.reserve(node_map.size());
    for(auto pair : node_map){
        nodes.push_back(pair.second);
    }
    return nodes;
}


/* Do not change the code below here */

/* These functions are used for importing graph from .dot files. */
std::int32_t* DiGraph::get_next_free_node_id_ptr(){
    return &next_free_node_id;
}

std::unordered_map<int32_t, Node*>* DiGraph::get_node_map_ptr(){
    return &node_map;
}
