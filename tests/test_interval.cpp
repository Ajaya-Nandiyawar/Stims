#include <gtest/gtest.h>
#include "interval_tree.h"
#include <vector>
#include <string>
#include <random>

TEST(IntervalTreeTest, DetectsOverlap) {
    IntervalTree tree;
    tree.insert({1000, 2000, "SKU-01", "RES-001"});
    
    auto hits = tree.query_overlap(1500, 2500);
    EXPECT_EQ(hits.size(), 1u);
    if (!hits.empty()) {
        EXPECT_EQ(hits[0].reservation_id, "RES-001");
    }
}

TEST(IntervalTreeTest, NoFalsePositive) {
    IntervalTree tree;
    tree.insert({1000, 2000, "SKU-01", "RES-001"});
    
    EXPECT_FALSE(tree.has_overlap(2001, 3000));
}

TEST(IntervalTreeTest, MultipleOverlaps) {
    IntervalTree tree;
    tree.insert({0, 500, "SKU-A", "RES-A"});
    tree.insert({300, 800, "SKU-B", "RES-B"});
    tree.insert({1000, 1500, "SKU-C", "RES-C"});
    
    auto hits = tree.query_overlap(400, 700);
    EXPECT_EQ(hits.size(), 2u);
    
    bool foundA = false, foundB = false;
    for (const auto& h : hits) {
        if (h.reservation_id == "RES-A") foundA = true;
        if (h.reservation_id == "RES-B") foundB = true;
    }
    EXPECT_TRUE(foundA);
    EXPECT_TRUE(foundB);
}

TEST(IntervalTreeTest, BoundaryExact) {
    IntervalTree tree;
    tree.insert({100, 200, "SKU-01", "RES-X"});
    
    // Closed interval check: 200 overlaps with [100, 200]
    EXPECT_TRUE(tree.has_overlap(200, 300));
    // 201 should not overlap
    EXPECT_FALSE(tree.has_overlap(201, 300));
}

TEST(IntervalTreeTest, MaxHighInvariant) {
    IntervalTree tree;
    std::mt19934 rng(42);
    std::uniform_int_distribution<long long> low_dist(0, 10000);
    std::uniform_int_distribution<long long> span_dist(1, 1000);

    for (int i = 0; i < 50; ++i) {
        long long low = low_dist(rng);
        long long high = low + span_dist(rng);
        tree.insert({low, high, "SKU", "RES-" + std::to_string(i)});
        ASSERT_TRUE(tree.verify_invariants()) << "Invariant failed after insert " << i;
    }
    
    EXPECT_TRUE(tree.verify_invariants());
}
