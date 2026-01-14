#include "test.h"

#include <cstdint>
#include <string>
#include <vector>

#include "Node.h"
#include "DiGraph.h"
#include "Matrix.h"
#include "utils.h"
#include "import.h"
#include "metrics.h"


TEST_F(CompileTest, test_metrics) {
    DiGraph D = create_grid_graph(5,5);
    double a = euclidean_distance(D.get_node_by_id(0), D.get_node_by_id(4));
    double b = euclidean_distance(D.get_node_by_id(0), 3.12, 4.51);
    double c = euclidean_distance(0.15, 12.12 , 3.1, 4.2);
    double d = get_total_edge_length(D.get_nodes());
    double e = openmp_get_total_edge_length(D.get_nodes());
}
