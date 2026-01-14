#pragma once
#include <cstdint>
#include <unordered_map>
#include <string>
#include <map>
#include <omp.h>

#include "Node.h"
#include "Matrix.h"

class DiGraph {
    private:
        std::int32_t next_free_node_id;
    public:
        std::unordered_map<int32_t, Node*> node_map;
        DiGraph();
        ~DiGraph();
        [[nodiscard]] std::int32_t get_node_count() const;
        Node* add_node();
        Node* add_node(double pos_x, double pos_y);
        Node* add_node_carelessly(std::int32_t new_node_id);
        Node* add_node_carelessly(std::int32_t new_node_id, double pos_x, double pos_y);
        void set_next_free_node_id(std::int32_t value);
        [[nodiscard]] Node* get_node_by_id(std::int32_t node_id) const;
        void add_edge(std::int32_t source_id, std::int32_t target_id);
        void export_to_dot_file(std::string file_path) const;
        void export_to_dot_file(std::string file_path, std::map<std::string, std::vector<std::pair<std::int32_t, std::int32_t>>>& color_edges) const;
        [[nodiscard]] Matrix<bool> get_adjacency_matrix_from_graph() const;
        [[nodiscard]] std::vector<Node*> get_nodes() const;
        omp_lock_t lck;

        [[nodiscard]] std::int32_t* get_next_free_node_id_ptr();
        [[nodiscard]] std::unordered_map<int32_t, Node*>* get_node_map_ptr();
};