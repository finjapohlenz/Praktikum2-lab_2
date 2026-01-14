#include "test.h"

#include <cstdint>
#include <string>
#include <vector>

#include "Node.h"



TEST_F(CompileTest, test_node) {
    Node N(42);
    std::int32_t x = N.get_id();
    Node A(21);
    N.add_in_edge(&A);
    N.add_out_edge(&A);
    std::vector<Node*> a = N.get_in_edges();
    std::vector<Node*> b = N.get_out_edges();
    Node B(312, 41.21, 4151.2);
    std::vector<Node*> c = B.in_edges;
    std::vector<Node*> d = B.out_edges;
    double x_pos = B.x_pos;
    double y_pos = B.y_pos;
    std::string s = B.plot_color;
    omp_set_lock(&(B.lck));
    omp_unset_lock(&(B.lck));
    std::vector<Node*> tmp_path = B.tmp_shortest_path_from_source;
}
