#include "routing.h"
#include <array>
#include <omp.h>

[[nodiscard]] double calculate_path_length(std::vector<Node*> const &path){
    if(path.size() <= 1) return 0.0;

    double len = 0.0;
    for(std::size_t i = 1; i < path.size(); ++i){
        len += euclidean_distance(path[i-1], path[i]);
    }
    return len;}


std::vector<Node*> sequential_greedy_path_search(Node* const source_ptr, Node* const target_ptr, std::string marking_color, std::vector<Node*> path_prefix){
    std::vector<Node*> dummy;
    return dummy;
}



std::vector<Node*> parallel_greedy_path_search(DiGraph const &D, Node* const source_ptr, Node* const target_ptr){
    std::vector<Node*> path;
    return path;
}
