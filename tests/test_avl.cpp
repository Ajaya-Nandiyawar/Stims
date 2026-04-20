#include <gtest/gtest.h>
#include "avl_tree.h"

TEST(AVLTreeTest, BasicInsertion) {
    AVLTree<int, std::string> tree;
    tree.insert(1, "test");
    ASSERT_NE(tree.search(1), nullptr);
}
