#include "test.h"
#include "utils.h"
#include "routing.h"


TEST_F(LabTest, test_lab_2_test_5a) {

    // check return in case of non-existent path
    DiGraph D = create_directional_grid_graph(50,50);

    std::vector<Node*> path;
    ASSERT_NO_THROW(path = sequential_greedy_path_search(D.get_node_by_id(2312), D.get_node_by_id(2), "orange", std::vector<Node*>()));
    ASSERT_EQ(path.size(), 0);

    // check search for source = target
    ASSERT_NO_THROW(path = sequential_greedy_path_search(D.get_node_by_id(2312), D.get_node_by_id(2312), "orange", std::vector<Node*>()));
    ASSERT_EQ(path.size(), 1);
    ASSERT_EQ(path[0], D.get_node_by_id(2312));

    // create graph with known reachability between nodes
    DiGraph E = create_grid_graph(50,50);
    Node* source_ptr = E.get_node_by_id(2312);
    Node* target_ptr = E.get_node_by_id(2);
    ASSERT_NO_THROW(path = sequential_greedy_path_search(source_ptr, target_ptr, "orange", std::vector<Node*>()));
    ASSERT_NE(path.size(), 0);

    // check the found path for correctness
    Node* last_visited_node = nullptr;
    for(Node* elem: path){
        if(last_visited_node == nullptr){
            // check if elem is a valid node and equal to the source node of the path search
            ASSERT_EQ(elem, source_ptr);
            ASSERT_EQ(elem->get_id(), source_ptr->get_id());
            last_visited_node = elem;
            continue;
        }
    
        // check if current node is a valid node in the graph and reachable from last_visited_node
        bool correct = false;
        // check if elem in last_visited_node->out_edges
        correct = false;
        for(auto n : last_visited_node->out_edges){
            if(n == elem){
                correct = true;
                break;
            }
        }
        ASSERT_TRUE(correct);

        // check if last_visited_node in elem->in_edges
        correct = false;
        for(auto n : elem->in_edges){
            if(n == last_visited_node){
                correct = true;
                break;
            }
        }
        ASSERT_TRUE(correct);

        // update last visited node
        last_visited_node = elem;
    }
    // last_visited_node should now be the target node
    ASSERT_EQ(last_visited_node, target_ptr);
    ASSERT_EQ(last_visited_node->get_id(), target_ptr->get_id());
}
