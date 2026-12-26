#include <gtest/gtest.h>
#include <stdexcept>
#include "translator.h"

TEST(StackTest, InitiallyEmpty) {
    Stack<int> st;
    EXPECT_TRUE(st.empty());
    EXPECT_EQ(st.size(), 0u);
}

TEST(StackTest, PushAndInspectTop) {
    Stack<int> st;
    st.push(5);
    EXPECT_FALSE(st.empty());
    EXPECT_EQ(st.top(), 5);

    st.push(10);
    EXPECT_EQ(st.top(), 10);
    EXPECT_EQ(st.size(), 2u);
}

TEST(StackTest, PopFollowsLifoOrder) {
    Stack<int> st;
    st.push(1);
    st.push(2);
    st.push(3);

    EXPECT_EQ(st.pop(), 3);
    EXPECT_EQ(st.pop(), 2);
    EXPECT_EQ(st.pop(), 1);
    EXPECT_TRUE(st.empty());
}

TEST(StackTest, OperationsOnEmptyThrow) {
    Stack<double> st;
    EXPECT_THROW(st.pop(), std::out_of_range);
    EXPECT_THROW(st.top(), std::out_of_range);
}

TEST(StackTest, ClearAndEquality) {
    Stack<int> a;
    Stack<int> b;
    a.push(1);
    a.push(2);
    b.push(1);
    b.push(2);

    EXPECT_EQ(a, b);
    b.pop();
    EXPECT_NE(a, b);

    a.clear();
    EXPECT_TRUE(a.empty());
    EXPECT_EQ(a.size(), 0u);
}