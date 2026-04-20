#include <gtest/gtest.h>
#include "interval_tree.h"

TEST(IntervalTreeTest, BasicQuery) {
    IntervalTree tree;
    tree.insert({10, 20});
    auto results = tree.query({15, 25});
    // Expected behavior mock
}
