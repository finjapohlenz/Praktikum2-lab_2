#include "test.h"

#include <cstdint>
#include <string>
#include <vector>

#include "Node.h"
#include "DiGraph.h"
#include "Matrix.h"
#include "utils.h"
#include "import.h"
#include "routing.h"


TEST_F(CompileTest, test_routing) {
    DiGraph D = create_grid_graph(5,5);
    std::vector<Node*> path;
    path.push_back(D.get_node_by_id(0));
    path.push_back(D.get_node_by_id(2));
    double a = calculate_path_length(path);
    std::vector<Node*> b = sequential_greedy_path_search(D.get_node_by_id(0), D.get_node_by_id(15), "orange", std::vector<Node*>());
    std::vector<Node*> c = parallel_greedy_path_search(D, D.get_node_by_id(0), D.get_node_by_id(15));
    std::vector<Node*> d = parallel_greedy_path_search(D, D.get_node_by_id(0), D.get_node_by_id(15));
}
