#pragma once
#include <functional>
#include <string>
#include <fstream>

#include "Matrix.h"
#include "DiGraph.h"
#include "Node.h"
#include "graph_maintenance.h"

[[nodiscard]] Matrix<bool> get_adjacency_matrix_from_graph(const DiGraph& graph);
[[nodiscard]] DiGraph get_graph_from_adjacency_matrix(const Matrix<bool>& adjacency_matrix);

[[nodiscard]] Matrix<bool> get_reachability_matrix(const DiGraph& graph);
[[nodiscard]] Matrix<bool> openmp_get_reachability_matrix(const DiGraph& graph);

[[nodiscard]] DiGraph create_grid_graph(std::int32_t dimension_x, std::int32_t dimension_y);

[[nodiscard]] DiGraph create_directional_grid_graph(std::int32_t dimension_x, std::int32_t dimension_y);

[[nodiscard]] DiGraph create_sparse_grid_graph(std::int32_t dimension_x, std::int32_t dimension_y, std::int32_t sparse_node_inclusion_probability, std::int32_t sparse_edge_probability);
