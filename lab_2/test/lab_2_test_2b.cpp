#include "test.h"
#include "utils.h"



TEST_F(LabTest, test_lab_2_test_2b) {
    // test openmp_multiply
    // test auf geworfenen fehler
    Matrix<std::int32_t> a(71,52);
    Matrix<std::int32_t> b(52,71);
    Matrix<std::int32_t> c(26,38);
    ASSERT_NO_THROW(a.openmp_multiply(b));
    ASSERT_NO_THROW(b.openmp_multiply(a));
    ASSERT_ANY_THROW(a.openmp_multiply(c));
    ASSERT_ANY_THROW(c.openmp_multiply(a));
    ASSERT_ANY_THROW(b.openmp_multiply(c));
    ASSERT_ANY_THROW(c.openmp_multiply(b));

    // test numerische werte
    Matrix<std::int32_t> A(3,3);
    Matrix<std::int32_t> B(3,2);
    A.set_content(0,0,2);
    A.set_content(0,1,61);
    A.set_content(0,2,18);
    A.set_content(1,0,7);
    A.set_content(1,1,34);
    A.set_content(1,2,14);
    A.set_content(2,0,4);
    A.set_content(2,1,0);
    A.set_content(2,2,1);

    B.set_content(0,0,12);
    B.set_content(0,1,3);
    B.set_content(1,0,7);
    B.set_content(1,1,1);
    B.set_content(2,0,5);
    B.set_content(2,1,73);

    auto C = A.openmp_multiply(B);
    ASSERT_EQ(C.get_rows(), 3);
    ASSERT_EQ(C.get_columns(), 2);

    ASSERT_EQ(C.get_content(0,0),541);
    ASSERT_EQ(C.get_content(0,1),1381);
    ASSERT_EQ(C.get_content(1,0),392);
    ASSERT_EQ(C.get_content(1,1),1077);
    ASSERT_EQ(C.get_content(2,0),53);
    ASSERT_EQ(C.get_content(2,1),85);

    // test boolesche werte
    Matrix<bool> D(3,2);
    Matrix<bool> E(2,3);
    D.set_content(0,0,true);
    D.set_content(0,1,false);
    D.set_content(1,0,true);
    D.set_content(1,1,true);
    D.set_content(2,0,true);
    D.set_content(2,1,false);

    E.set_content(0,0,true);
    E.set_content(0,1,false);
    E.set_content(0,2,false);
    E.set_content(1,0,true);
    E.set_content(1,1,false);
    E.set_content(1,2,true);

    auto F = D.openmp_multiply(E);
    ASSERT_EQ(F.get_columns(), 3);
    ASSERT_EQ(F.get_rows(), 3);
    
    ASSERT_EQ(F.get_content(0,0),true);
    ASSERT_EQ(F.get_content(0,1),false);
    ASSERT_EQ(F.get_content(0,2),false);
    ASSERT_EQ(F.get_content(1,0),true);
    ASSERT_EQ(F.get_content(1,1),false);
    ASSERT_EQ(F.get_content(1,2),true);
    ASSERT_EQ(F.get_content(2,0),true);
    ASSERT_EQ(F.get_content(2,1),false);
    ASSERT_EQ(F.get_content(2,2),false);
}
