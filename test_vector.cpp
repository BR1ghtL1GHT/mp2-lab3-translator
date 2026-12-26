#include <gtest/gtest.h>
#include <stdexcept>
#include <utility>
#include "translator.h"

TEST(VectorTest, InitiallyEmpty) {
    Vector<int> vec;
    EXPECT_TRUE(vec.empty());
    EXPECT_EQ(vec.size(), 0u);
    EXPECT_GE(vec.capacity(), 0u);
}

TEST(VectorTest, AppendAndElementAccess) {
    Vector<int> vec;
    for (int i = 0; i < 20; ++i) {
        vec.push_back(i * 10);
    }

    EXPECT_FALSE(vec.empty());
    EXPECT_EQ(vec.size(), 20u);
    EXPECT_EQ(vec[0], 0);
    EXPECT_EQ(vec[10], 100);
    EXPECT_EQ(vec.back(), 190);
}

TEST(VectorTest, PopBackBehavior) {
    Vector<int> vec;
    EXPECT_THROW(vec.pop_back(), std::out_of_range);

    vec.push_back(1);
    vec.push_back(2);
    vec.pop_back();

    EXPECT_EQ(vec.size(), 1u);
    EXPECT_EQ(vec.back(), 1);
}

TEST(VectorTest, BoundsCheckedAccess) {
    Vector<int> vec(5, 42);
    EXPECT_EQ(vec.at(4), 42);
    EXPECT_THROW(vec.at(5), std::out_of_range);
}

TEST(VectorTest, DeepCopySemantics) {
    Vector<int> original;
    original.push_back(10);
    original.push_back(20);

    Vector<int> copied(original);
    copied[0] = 99;
    EXPECT_EQ(original[0], 10);
    EXPECT_EQ(copied[0], 99);

    Vector<int> assigned;
    assigned = original;
    assigned[1] = 88;
    EXPECT_EQ(original[1], 20);
    EXPECT_EQ(assigned[1], 88);
}

TEST(VectorTest, MoveAndClear) {
    Vector<int> source;
    source.push_back(7);
    source.push_back(14);

    Vector<int> moved(std::move(source));
    EXPECT_EQ(moved.size(), 2u);
    EXPECT_EQ(moved[0], 7);
    EXPECT_EQ(moved[1], 14);

    moved.clear();
    EXPECT_TRUE(moved.empty());
    EXPECT_EQ(moved.size(), 0u);
}