#pragma once
#include <vector>
#include <cstdint>
#include <string>
#include <omp.h>

struct NodeDescription {
    std::int32_t id;
    bool position_information_valid;
    double x_pos;
    double y_pos;
};

class Node {
    private:
        std::int32_t id;

    public:
        Node(std::int32_t id);
        Node(std::int32_t id, double x_pos, double y_pos);
        ~Node();
        std::vector<Node*> in_edges;
        std::vector<Node*> out_edges;
        [[nodiscard]] std::int32_t get_id();
        void add_in_edge(Node* source);
        void add_out_edge(Node* target);
        [[nodiscard]] std::vector<Node*> get_in_edges();
        [[nodiscard]] std::vector<Node*> get_out_edges();
        const double x_pos;
        const double y_pos;
        std::string plot_color = "black";
        omp_lock_t lck;
        std::vector<Node*> tmp_shortest_path_from_source;
};