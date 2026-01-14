#include "test.h"

#include <cstdint>
#include <string>
#include <vector>

#include "Node.h"
#include "DiGraph.h"
#include "Matrix.h"
#include "utils.h"
#include "import.h"


TEST_F(CompileTest, test_import) {
    DiGraph D = create_grid_graph(5,5);
    std::string file_path = "test_compilation.test_import.D.dot";
    D.export_to_dot_file(file_path);
    DiGraph E = get_graph_from_file(file_path);
    DiGraph F = get_graph_from_file_parallel(file_path);
    std::vector<NodeDescription> a = get_node_information_from_file(file_path);
    std::vector<std::pair<std::int32_t, std::int32_t>> b = get_edges_from_file(file_path);
}
