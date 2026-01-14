#pragma once

#include <math.h>
#include "Node.h"
#include <vector>

[[nodiscard]] double euclidean_distance(const Node* const A , const Node* const B);
[[nodiscard]] double euclidean_distance(const Node* const A , double B_pos_x, double B_pos_y);
[[nodiscard]] double euclidean_distance(double A_pos_x, double A_pos_y , double B_pos_x, double B_pos_y);

[[nodiscard]] double get_total_edge_length(const std::vector<Node*>& nodes);
[[nodiscard]] double openmp_get_total_edge_length(const std::vector<Node*>& nodes);