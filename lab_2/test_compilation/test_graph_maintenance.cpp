#include "test.h"

#include <cstdint>
#include <string>
#include <vector>

#include "Node.h"
#include "DiGraph.h"
#include "Matrix.h"
#include "utils.h"
#include "graph_maintenance.h"


TEST_F(CompileTest, test_graph_maintenance) {
    DiGraph D;
    std::vector<NodeDescription> n;
    NodeDescription nd1;
    nd1.id = 1;
    nd1.position_information_valid = false;
    n.push_back(nd1);
    NodeDescription nd2;
    nd2.id = 2;
    nd2.position_information_valid = false;
    n.push_back(nd2);
    register_nodes(D, n);
    std::vector<std::pair<std::int32_t, std::int32_t>> e;
    e.push_back(std::make_pair(nd1.id, nd2.id));
    register_edges(D,e);

    std::vector<std::int32_t> dn;
    dn.push_back(1);
    delete_nodes(D, dn);
    
    DiGraph E;
    register_nodes(E,n);
    register_edges_parallel(E, e);
    delete_nodes_parallel(E, dn);
}
