#include "test.h"

#include <cstdint>
#include <string>
#include <vector>

#include "Node.h"
#include "DiGraph.h"
#include "Matrix.h"
#include "utils.h"
#include "import.h"
#include "vicinity.h"


TEST_F(CompileTest, test_vicinity) {
    DiGraph D = create_grid_graph(5,5);
    std::vector<Node*> a = find_nodes_in_vicinity(D.get_nodes(), 2.0, 2.0, 1.4);
    std::vector<Node*> b = parallel_find_nodes_in_vicinity(D.get_nodes(), 2.0, 2.0, 1.4);
}
