#include "test.h"
#include "utils.h"
#include "metrics.h"


TEST_F(LabTest, test_lab_2_test_3b) {
    // Test variant 1
    ASSERT_NEAR(euclidean_distance(0,0,0,0), 0.0, 0.0001);
    ASSERT_NEAR(euclidean_distance(0,0,3,0), 3.0, 0.0001);
    ASSERT_NEAR(euclidean_distance(0,0,0,3), 3.0, 0.0001);
    ASSERT_NEAR(euclidean_distance(3,0,0,0), 3.0, 0.0001);
    ASSERT_NEAR(euclidean_distance(0,3,0,0), 3.0, 0.0001);
    
    ASSERT_NEAR(euclidean_distance(0,0,10,10), 14.14214, 0.0001);
    ASSERT_NEAR(euclidean_distance(0,10,0,10), 0.0, 0.0001);
    ASSERT_NEAR(euclidean_distance(10,10,0,0), 14.14214, 0.0001);
    ASSERT_NEAR(euclidean_distance(3,3,-7,-7), 14.14214, 0.0001);
    ASSERT_NEAR(euclidean_distance(51.41, -631.13, -142.2412, 562), 1208.7431423, 0.0001);

    // Test variant 2
    DiGraph D;
    Node* n1 = D.add_node(0,0);
    Node* n2 = D.add_node(3,0);
    Node* n3 = D.add_node(0,3);
    Node* n4 = D.add_node(0,10);
    Node* n5 = D.add_node(10,10);
    Node* n6 = D.add_node(3,3);
    Node* n7 = D.add_node(51.41,-631.13);

    ASSERT_NEAR(euclidean_distance(n1,0,0), 0.0, 0.0001);
    ASSERT_NEAR(euclidean_distance(n1,3,0), 3.0, 0.0001);
    ASSERT_NEAR(euclidean_distance(n1,0,3), 3.0, 0.0001);
    ASSERT_NEAR(euclidean_distance(n2,0,0), 3.0, 0.0001);
    ASSERT_NEAR(euclidean_distance(n3,0,0), 3.0, 0.0001);
    
    ASSERT_NEAR(euclidean_distance(n1,10,10), 14.14214, 0.0001);
    ASSERT_NEAR(euclidean_distance(n4,0,10), 0.0, 0.0001);
    ASSERT_NEAR(euclidean_distance(n5,0,0), 14.14214, 0.0001);
    ASSERT_NEAR(euclidean_distance(n6,-7,-7), 14.14214, 0.0001);
    ASSERT_NEAR(euclidean_distance(n7, -142.2412, 562), 1208.7431423, 0.0001);

    // Test variant 3
    DiGraph E;
    Node* n11 = E.add_node(0,0);
    Node* n12 = E.add_node(3,0);
    Node* n13 = E.add_node(0,3);
    Node* n14 = E.add_node(0,10);
    Node* n15 = E.add_node(10,10);
    Node* n16 = E.add_node(3,3);
    Node* n17 = E.add_node(51.41,-631.13);
    Node* n18 = E.add_node(-7,-7);
    Node* n19 = E.add_node(-142.2412, 562);

    ASSERT_NEAR(euclidean_distance(n11,n11), 0.0, 0.0001);
    ASSERT_NEAR(euclidean_distance(n11,n12), 3.0, 0.0001);
    ASSERT_NEAR(euclidean_distance(n11,n13), 3.0, 0.0001);
    ASSERT_NEAR(euclidean_distance(n12,n11), 3.0, 0.0001);
    ASSERT_NEAR(euclidean_distance(n13,n11), 3.0, 0.0001);
    
    ASSERT_NEAR(euclidean_distance(n11,n15), 14.14214, 0.0001);
    ASSERT_NEAR(euclidean_distance(n14,n14), 0.0, 0.0001);
    ASSERT_NEAR(euclidean_distance(n15,n11), 14.14214, 0.0001);
    ASSERT_NEAR(euclidean_distance(n16,n18), 14.14214, 0.0001);
    ASSERT_NEAR(euclidean_distance(n17,n19), 1208.7431423, 0.0001);
}
