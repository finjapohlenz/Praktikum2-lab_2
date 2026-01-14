#pragma once

#include <vector>
#include "Node.h"

[[nodiscard]] std::vector<Node*> find_nodes_in_vicinity(const std::vector<Node*>& nodes, double center_pos_x, double center_pos_y, double radius);

[[nodiscard]] std::vector<Node*> parallel_find_nodes_in_vicinity(const std::vector<Node*>& nodes, double center_pos_x, double center_pos_y, double radius);