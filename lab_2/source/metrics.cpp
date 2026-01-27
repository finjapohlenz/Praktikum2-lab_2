#include "metrics.h"
#include <omp.h>



[[nodiscard]] double euclidean_distance(const Node* const A , const Node* const B) {
    return euclidean_distance(A->x_pos, A->y_pos, B->x_pos, B->y_pos);
}

[[nodiscard]] double euclidean_distance(const Node* const A , double B_pos_x, double B_pos_y){
    return euclidean_distance(A->x_pos, A->y_pos, B_pos_x, B_pos_y);
}

[[nodiscard]] double euclidean_distance(double A_pos_x, double A_pos_y , double B_pos_x, double B_pos_y){
    const double dx = A_pos_x - B_pos_x;
    const double dy = A_pos_y - B_pos_y;
    return sqrt(dx*dx + dy*dy);
    return 0.0;
}


[[nodiscard]] double get_total_edge_length(const std::vector<Node*>& nodes){
    double total = 0.0;

    for(const Node* n : nodes){
        for(const Node* tgt : n->out_edges){
            total += euclidean_distance(n, tgt);
        }
    }

    return total;}

[[nodiscard]] double openmp_get_total_edge_length(const std::vector<Node*>& nodes){
    double total = 0.0;

    #pragma omp parallel for reduction(+:total)
    for(std::int64_t i = 0; i < static_cast<std::int64_t>(nodes.size()); ++i){
        const Node* n = nodes[static_cast<std::size_t>(i)];
        for(const Node* tgt : n->out_edges){
            total += euclidean_distance(n, tgt);
        }
    }

    return total;
}
