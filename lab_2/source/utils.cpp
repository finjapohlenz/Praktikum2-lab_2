#include "utils.h"
#include <iostream>
#include <algorithm>
#include <stdexcept>
#include <unordered_set>
#include "metrics.h"
#include <omp.h>
#include "import.h"


DiGraph get_graph_from_adjacency_matrix(const Matrix<bool>& adjacency_matrix){
    // collect nodes to be registered
    std::unordered_set<std::int32_t> connected_nodes;
    auto rows = adjacency_matrix.get_rows();
    auto cols = adjacency_matrix.get_columns();
    for(std::int32_t node_id = 0; node_id < cols; ++node_id){
        for(std::int32_t j = 0; j < rows; ++j){
            // check outgoing edges of node_id
            if(adjacency_matrix.get_content(node_id, j) == true){
                connected_nodes.insert(node_id);
                break;
            }
            // check incoming edges of node_id
            if(adjacency_matrix.get_content(j, node_id) == true){
                connected_nodes.insert(node_id);
                break;
            }
        }
    }
    // register nodes
    DiGraph D;
    std::int32_t max_node_id = 0;
    for(auto node_id: connected_nodes){
        if(node_id > max_node_id){
            max_node_id = node_id;
        }
        D.add_node_carelessly(node_id);
    }
    D.set_next_free_node_id(max_node_id+1);

    // register edges
    for(std::int32_t node_id = 0; node_id < cols; ++node_id){
        for(std::int32_t j = 0; j < rows; ++j){
            // check outgoing edges of node_id
            if(adjacency_matrix.get_content(node_id, j) == true){
                D.add_edge(node_id, j);
            }
        }
    }

    return D;
}

Matrix<bool> get_reachability_matrix(const DiGraph& graph){
    // R = A + A² + ... + A^n (für n Anzahl der Knoten)
    // Note: since the assignment operator is not required to be defined, the reference implementation relies
    // on the .get_content and .set_content methods. Other, more efficient implementations are easily conceivable.
    // initialize
    auto adj_mat = graph.get_adjacency_matrix_from_graph();
    auto r_mat = adj_mat;
    // set trivial reachability on diagonal
    for(std::int32_t i = 0; i < r_mat.get_rows(); ++i){
        r_mat.set_content(i, i, true);
    }

    for(std::int32_t n = 2; n < graph.get_node_count(); ++n){
        auto tmp_mat = adj_mat;
        for(std::int32_t i = 1; i < n; ++i){
            tmp_mat = tmp_mat * adj_mat;
        }
        r_mat = r_mat + tmp_mat;
    }
    return r_mat;
}

Matrix<bool> openmp_get_reachability_matrix(const DiGraph& graph){
    // R = A + A² + ... + A^n (für n Anzahl der Knoten)
    // Note: since the assignment operator is not required to be defined, the reference implementation relies
    // on the .get_content and .set_content methods. Other, more efficient implementations are easily conceivable.
    // initialize
    auto adj_mat = graph.get_adjacency_matrix_from_graph();
    auto r_mat = adj_mat;
    // set trivial reachability on diagonal
    for(std::int32_t i = 0; i < r_mat.get_rows(); ++i){
        r_mat.set_content(i, i, true);
    }

    for(std::int32_t n = 2; n < graph.get_node_count(); ++n){
        auto tmp_mat = adj_mat;
        for(std::int32_t i = 1; i < n; ++i){
            tmp_mat = tmp_mat.openmp_multiply(adj_mat);
        }
        // overwrite r_mat with r_mat + tmp_mat
        r_mat = r_mat.openmp_add(tmp_mat);
    }
    return r_mat;
}

DiGraph create_grid_graph(std::int32_t dimension_x, std::int32_t dimension_y){
    DiGraph D;
    // add nodes
    std::map<std::pair<std::int32_t, std::int32_t>, Node*> position_to_node_map;
    for(std::int32_t x = 0; x < dimension_x; ++x){
        for(std::int32_t y = 0; y < dimension_y; ++y){
            Node* node_ptr = D.add_node(x, y);    
            position_to_node_map[std::make_pair(x,y)] = node_ptr;
        }
    }

    // connect neighboring nodes
    for(std::int32_t x = 0; x < dimension_x; ++x){
        for(std::int32_t y = 0; y < dimension_y; ++y){
            //std::cout << "x: " << x << " " << "y: " << y << std::endl;
            Node* source = position_to_node_map[std::make_pair(x,y)];
            if(y != dimension_y - 1){
                Node* up = position_to_node_map[std::make_pair(x,y+1)];  
                D.add_edge(source->get_id(), up->get_id());
            }
            if(y != 0){
                Node* down = position_to_node_map[std::make_pair(x,y-1)];
                D.add_edge(source->get_id(), down->get_id());
            }

            if(x != dimension_x-1){
                Node* right = position_to_node_map[std::make_pair(x+1,y)];
                D.add_edge(source->get_id(), right->get_id());
            }

            if(x != 0){
                Node* left = position_to_node_map[std::make_pair(x-1,y)];
                D.add_edge(source->get_id(), left->get_id());
            }              
        }
    }
    return D;
}

DiGraph create_directional_grid_graph(std::int32_t dimension_x, std::int32_t dimension_y){
    DiGraph D;
    // add nodes
    std::map<std::pair<std::int32_t, std::int32_t>, Node*> position_to_node_map;
    for(std::int32_t x = 0; x < dimension_x; ++x){
        for(std::int32_t y = 0; y < dimension_y; ++y){
            Node* node_ptr = D.add_node(x, y);    
            position_to_node_map[std::make_pair(x,y)] = node_ptr;
        }
    }

    // connect neighboring nodes
    for(std::int32_t x = 0; x < dimension_x; ++x){
        for(std::int32_t y = 0; y < dimension_y; ++y){
            //std::cout << "x: " << x << " " << "y: " << y << std::endl;
            Node* source = position_to_node_map[std::make_pair(x,y)];
            if(y != dimension_y - 1){
                Node* up = position_to_node_map[std::make_pair(x,y+1)];  
                D.add_edge(source->get_id(), up->get_id());
            }

            if(x != dimension_x-1){
                Node* right = position_to_node_map[std::make_pair(x+1,y)];
                D.add_edge(source->get_id(), right->get_id());
            }          
        }
    }
    return D;
}

DiGraph create_sparse_grid_graph(std::int32_t dimension_x, std::int32_t dimension_y, std::int32_t sparse_node_inclusion_probability, std::int32_t sparse_edge_probability){
    srand(time(0));
    DiGraph D;
    // add nodes
    Node* node_0_0 = nullptr;
    Node* node_max_max = nullptr;
    for(std::int32_t x = 0; x < dimension_x; ++x){
        for(std::int32_t y = 0; y < dimension_y; ++y){
            // always keep node (0,0) and (dimension_x, dimension_y) to preserve plotting dimensions
            if((x == 0 && y == 0)){
                node_0_0 = D.add_node(x,y);
                continue;
            }
            if((x == dimension_x -1 ) && (y == dimension_y - 1)){
                node_max_max = D.add_node(x,y);
                continue;
            }
            int randomNum = rand() % 101;
            if(randomNum <= sparse_node_inclusion_probability){
                D.add_node(x, y);    
            }
        }
    }
    // calculate maximum distance between two nodes
    double max_distance = euclidean_distance(node_0_0, node_max_max);
    
    // create edges
    auto nodes = D.get_nodes();
    std::vector<std::pair<std::int32_t, std::int32_t>> edges;
    for(auto source : nodes){
        for(auto target : nodes){
            double dist = euclidean_distance(source, target);
            int randomNum = rand() % 101;
            randomNum = randomNum * (1.0 - (dist / max_distance));  // prioritize local connections to mimic a road net, for example
            if(randomNum > (100 - sparse_edge_probability)){
                edges.push_back(std::make_pair(source->get_id(), target->get_id()));
            }
        }
    }
    register_edges(D, edges);

    return D;
}

