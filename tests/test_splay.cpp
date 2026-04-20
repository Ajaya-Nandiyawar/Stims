#include <gtest/gtest.h>
#include "splay_tree.h"

TEST(SplayTreeTest, BasicSearch) {
    SplayTree<int, int> tree;
    tree.insert(5, 100);
    ASSERT_NE(tree.search(5), nullptr);
}
