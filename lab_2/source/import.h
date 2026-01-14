#include <string>

#include "DiGraph.h"

[[nodiscard]] DiGraph get_graph_from_file(const std::string path);

[[nodiscard]] DiGraph get_graph_from_file_parallel(const std::string path);

[[nodiscard]] std::vector<NodeDescription> get_node_information_from_file(const std::string path);

[[nodiscard]] std::vector<std::pair<std::int32_t, std::int32_t>> get_edges_from_file(const std::string path);