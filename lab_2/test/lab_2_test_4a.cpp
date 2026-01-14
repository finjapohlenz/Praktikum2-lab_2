#include "test.h"
#include "utils.h"
#include "import.h"


TEST_F(LabTest, test_lab_2_test_4a) {
    std::vector<std::pair<std::int32_t, std::int32_t>> edges;
    

    DiGraph D;
    Node* n1 = D.add_node();
    Node* n2 = D.add_node();
    Node* n3 = D.add_node();
    Node* n4 = D.add_node();

    // check empty edges
    ASSERT_NO_THROW(register_edges_parallel(D, edges));
    // check self edge
    edges.push_back(std::make_pair(n1->get_id(), n1->get_id()));
    ASSERT_NO_THROW(register_edges_parallel(D, edges));
    ASSERT_EQ(n1->get_out_edges().size(), 1);
    ASSERT_EQ(n1->get_in_edges().size(), 1);
    ASSERT_EQ(n1->get_out_edges()[0], n1);
    ASSERT_EQ(n1->get_in_edges()[0], n1);

    // check regular edges
    edges.clear();
    edges.push_back(std::make_pair(n1->get_id(), n2->get_id()));
    edges.push_back(std::make_pair(n1->get_id(), n3->get_id()));
    edges.push_back(std::make_pair(n2->get_id(), n3->get_id()));
    edges.push_back(std::make_pair(n2->get_id(), n4->get_id()));
    edges.push_back(std::make_pair(n3->get_id(), n4->get_id()));
    
    ASSERT_NO_THROW(register_edges_parallel(D, edges));
    ASSERT_EQ(n1->get_out_edges().size(), 3);
    ASSERT_EQ(n2->get_out_edges().size(), 2);
    ASSERT_EQ(n3->get_out_edges().size(), 1);
    ASSERT_EQ(n4->get_out_edges().size(), 0);
    ASSERT_EQ(n1->get_in_edges().size(), 1);
    ASSERT_EQ(n2->get_in_edges().size(), 1);
    ASSERT_EQ(n3->get_in_edges().size(), 2);
    ASSERT_EQ(n4->get_in_edges().size(), 2);

    ASSERT_EQ(n3->get_out_edges()[0], n4);
    ASSERT_EQ(n1->get_in_edges()[0], n1);
    ASSERT_EQ(n2->get_in_edges()[0], n1);

    bool correct;
    // check if n1 in n1->out_edges
    correct = false;
    for(auto n : n1->out_edges){
        if(n == n1){
            correct = true;
            break;
        }
    }
    ASSERT_TRUE(correct);

    // check if n2 in n1->out_edges
    correct = false;
    for(auto n : n1->out_edges){
        if(n == n2){
            correct = true;
            break;
        }
    }
    ASSERT_TRUE(correct);

    // check if n3 in n1->out_edges
    correct = false;
    for(auto n : n1->out_edges){
        if(n == n3){
            correct = true;
            break;
        }
    }
    ASSERT_TRUE(correct);

    // check if n3 in n2->out_edges
    correct = false;
    for(auto n : n2->out_edges){
        if(n == n3){
            correct = true;
            break;
        }
    }
    ASSERT_TRUE(correct);

    // check if n4 in n2->out_edges
    correct = false;
    for(auto n : n2->out_edges){
        if(n == n4){
            correct = true;
            break;
        }
    }
    ASSERT_TRUE(correct);

    // check if n1 in n3->in_edges
    correct = false;
    for(auto n : n3->in_edges){
        if(n == n1){
            correct = true;
            break;
        }
    }
    ASSERT_TRUE(correct);

    // check if n2 in n3->in_edges
    correct = false;
    for(auto n : n3->in_edges){
        if(n == n2){
            correct = true;
            break;
        }
    }
    ASSERT_TRUE(correct);

    // check if n2 in n4->in_edges
    correct = false;
    for(auto n : n4->in_edges){
        if(n == n2){
            correct = true;
            break;
        }
    }
    ASSERT_TRUE(correct);

    // check if n3 in n4->in_edges
    correct = false;
    for(auto n : n4->in_edges){
        if(n == n3){
            correct = true;
            break;
        }
    }
    ASSERT_TRUE(correct);
}
