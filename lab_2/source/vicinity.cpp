#include "vicinity.h"
#include "metrics.h"
#include <omp.h>

[[nodiscard]] std::vector<Node*> find_nodes_in_vicinity(const std::vector<Node*>& nodes, double center_pos_x, double center_pos_y, double radius){
    const std::vector<Node*>& nodes,
    double center_pos_x, double center_pos_y,
    double radius
){
    std::vector<Node*> vicinity_nodes;
    if(radius < 0.0) return vicinity_nodes;

    const double r2 = radius * radius;

    for(Node* n : nodes){
        const double dx = n->x_pos - center_pos_x;
        const double dy = n->y_pos - center_pos_y;
        if(dx*dx + dy*dy <= r2){          
            vicinity_nodes.push_back(n);
        }
    }

    return vicinity_nodes;
}

[[nodiscard]] std::vector<Node*> parallel_find_nodes_in_vicinity(const std::vector<Node*>& nodes, double center_pos_x, double center_pos_y, double radius){
    std::vector<Node*> vicinity_nodes;
    return vicinity_nodes;
}

