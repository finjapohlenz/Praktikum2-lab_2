#pragma once
#include <vector>
#include "Node.h"
#include "metrics.h"
#include "DiGraph.h"

[[nodiscard]] double calculate_path_length(std::vector<Node*> const &path);

std::vector<Node*> sequential_greedy_path_search(Node* const source_ptr, Node* const target_ptr, std::string marking_color, std::vector<Node*> path_prefix);

std::vector<Node*> parallel_greedy_path_search(DiGraph const &D, Node* const source_ptr, Node* const target_ptr);