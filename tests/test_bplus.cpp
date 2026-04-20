#include <gtest/gtest.h>
#include "bplus_tree.h"

TEST(BPlusTreeTest, BasicIndex) {
    BPlusTree<int, int> tree;
    tree.insert(1, 1);
    ASSERT_NE(tree.search(1), nullptr);
}
