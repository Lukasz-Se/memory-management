#include "weak_ptr.hpp"
#include "gtest/gtest.h"

template class my::weak_ptr<int>;

TEST(WeakPtr_Constructor, GivenSharedPtr_WhenWeakPtrUseCount_ThenReturn_1)
{
    int *raw_ptr = new int(10);
    my::shared_ptr<int> sp(raw_ptr);

    my::weak_ptr<int> cut(sp);

    EXPECT_EQ(1, cut.use_count());
}

TEST(WeakPtr_Contructor, GivenWeakPtrFromSharedPtr_WhenConstructed_ThenUseCountIsUnchanged)
{
    int *raw_ptr = new int(10);
    my::shared_ptr<int> sp1(raw_ptr);
    size_t initial_usecount = sp1.use_count();
    my::weak_ptr<int> cut(sp1);
    size_t final_usecount = cut.use_count();

    EXPECT_EQ(initial_usecount, final_usecount);
}

TEST(WeakPtr_MoveContructor, GivenWeakPtrFromSharedPtr_WhenMovedToANotherWeakPtr_ThenExpiredShouldReturnTrue)
{
    int *raw_ptr = new int(10);
    my::shared_ptr<int> sp1(raw_ptr);
    my::weak_ptr<int> cut(sp1);
    my::weak_ptr<int> destination_wp(std::move(cut));

    EXPECT_EQ(destination_wp.use_count(), 1);
    EXPECT_NE(destination_wp.lock().get(), nullptr);
    EXPECT_EQ(cut.lock().get(), nullptr);
    EXPECT_TRUE(cut.expired());
}

TEST(WeakPtr_MoveOperator, GivenWeakPtrFromSharedPtr_WhenMovedToANotherWeakPtr_ThenExpiredShouldReturnTrue)
{
    int *raw_ptr = new int(10);
    my::shared_ptr<int> sp1(raw_ptr);
    my::weak_ptr<int> cut(sp1);
    my::weak_ptr<int> destination_wp;
    destination_wp = std::move(cut);

    EXPECT_EQ(destination_wp.use_count(), 1);
    EXPECT_NE(destination_wp.lock().get(), nullptr);
    EXPECT_EQ(cut.lock().get(), nullptr);
    EXPECT_TRUE(cut.expired());
}

TEST(WeakPtr_Lock, GivenWeakPtrFromSharedPtr_WhenLock_ThenUseCountReturn_2)
{
    int *raw_ptr = new int(10);
    my::shared_ptr<int> initial_sp(raw_ptr);
    my::weak_ptr<int> cut(initial_sp);

    my::shared_ptr<int> output_sp = cut.lock();

    ASSERT_NE(nullptr, output_sp.get());
    ASSERT_EQ(initial_sp.get(), output_sp.get());
    EXPECT_EQ(2, output_sp.use_count());
}

TEST(WeakPtr_Lock, GivenWeakPtrFromEmptySharedPtr_WhenLock_ThenReturnsEmptySharedPtr)
{
    my::shared_ptr<int> sp1;
    my::weak_ptr<int> cut(sp1);

    my::shared_ptr<int> sp2 = cut.lock();

    EXPECT_EQ(sp2.get(), nullptr);
}

TEST(WeakPtr_Reset, GivenWeakPtrFromSharedPtr_WhenReset_ThenReturnsEmptyWeakPtr)
{
    int *raw_ptr = new int(10);
    my::shared_ptr<int> sp1(raw_ptr);
    my::weak_ptr<int> cut(sp1);

    cut.reset();

    EXPECT_EQ(cut.use_count(), 0);
    EXPECT_EQ(cut.lock().get(), nullptr);
}

TEST(WeakPtr_Expired, GivenWeakPtrFromSharedPtr_WhenSharedPtrIsOutOfScope_ThenExpiredReturnsTrue)
{
    my::weak_ptr<int> cut;
    {
        int *raw_ptr = new int(10);
        my::shared_ptr<int> sp1(raw_ptr);
        cut = sp1;
    }

    EXPECT_TRUE(cut.expired());
}

TEST(WeakPtr_Lock, GivenExpiredWeakPtr_WhenLock_ThenReturnsEmptySharedPt)
{
    my::weak_ptr<int> cut;
    {
        int *raw_ptr = new int(10);
        my::shared_ptr<int> sp1(raw_ptr);
        cut = sp1;
    }

    my::shared_ptr<int> sp2 = cut.lock();

    EXPECT_EQ(sp2.get(), nullptr);
}
