#pragma once
#include "DiGraph.h"
#include <vector>
#include "Node.h"
#include <omp.h>

void register_nodes(DiGraph& D, std::vector<NodeDescription> const &nodes);

void register_edges(DiGraph& D, std::vector<std::pair<std::int32_t, std::int32_t>> const &edges);

void register_edges_parallel(DiGraph& D, std::vector<std::pair<std::int32_t, std::int32_t>> const &edges);

void delete_nodes(DiGraph& D, std::vector<std::int32_t> const &nodes);
void delete_nodes_parallel(DiGraph& D, std::vector<std::int32_t> const &nodes);