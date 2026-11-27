#include "weak_ptr.hpp"
#include "gtest/gtest.h"

template class my::weak_ptr<int>;

class PointerConstructor : public ::testing::Test
{
public:
    int *temp = new int(10);
};

TEST_F(PointerConstructor, One_shared_pointer_use_count_should_return_1)
{
    my::shared_ptr<int> sp(temp);
    my::weak_ptr<int> cut(sp);
    EXPECT_EQ(1, cut.use_count());
}

