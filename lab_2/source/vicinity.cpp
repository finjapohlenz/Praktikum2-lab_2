#include "vicinity.h"
#include "metrics.h"
#include <omp.h>

[[nodiscard]] std::vector<Node*> find_nodes_in_vicinity(const std::vector<Node*>& nodes,
                                                       double center_pos_x,
                                                       double center_pos_y,
                                                       double radius){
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

[[nodiscard]] std::vector<Node*> parallel_find_nodes_in_vicinity(const std::vector<Node*>& nodes,
                                                                 double center_pos_x,
                                                                 double center_pos_y,
                                                                 double radius){
    std::vector<Node*> vicinity_nodes;
    if(radius < 0.0) return vicinity_nodes;

    const double r2 = radius * radius;
    const int max_threads = omp_get_max_threads();
    std::vector<std::vector<Node*>> local(static_cast<std::size_t>(max_threads));

    #pragma omp parallel
    {
        const int tid = omp_get_thread_num();
        auto& buf = local[static_cast<std::size_t>(tid)];

        #pragma omp for nowait
        for(std::int64_t i = 0; i < static_cast<std::int64_t>(nodes.size()); ++i){
            Node* n = nodes[static_cast<std::size_t>(i)];
            const double dx = n->x_pos - center_pos_x;
            const double dy = n->y_pos - center_pos_y;
            if(dx*dx + dy*dy <= r2){
                buf.push_back(n);
            }
        }
    }

    std::size_t total = 0;
    for(const auto& v : local) total += v.size();

    vicinity_nodes.reserve(total);
    for(auto& v : local){
        vicinity_nodes.insert(vicinity_nodes.end(), v.begin(), v.end());
    }

    return vicinity_nodes;
}


