#include <gtest/gtest.h>
#include "persistent_avl.h"

TEST(PersistentAVLTest, VersionCheck) {
    PersistentAVL<int, int> tree;
    tree.insert(1, 100); // Version 0
    ASSERT_NE(tree.search(1, 0), nullptr);
}
