#pragma once
#include <string>
#include <vector>
#include "reservation.h"

class IntervalTree {
public:
    void insert(const Interval& interval);
    bool remove(const std::string& reservation_id);

    // Returns ALL intervals overlapping [qLow, qHigh]
    std::vector<Interval> query_overlap(long long qLow, long long qHigh) const;

    // Returns true if ANY interval overlaps [qLow, qHigh]
    bool has_overlap(long long qLow, long long qHigh) const;

    // Testing helper
    bool verify_invariants() const;

private:
    struct Node {
        Interval interval;
        long long max_high; // KEY augmentation field
        int height = 1;
        Node* left = nullptr;
        Node* right = nullptr;

        Node(const Interval& iv) : interval(iv), max_high(iv.high) {}
    };

    Node* root = nullptr;

    void update_max(Node* n); // recompute max_high from children
    Node* insert(Node* node, const Interval& iv);
    Node* remove(Node* node, const std::string& reservation_id, bool& success);
    Node* rebalance(Node* node);
    Node* rotate_right(Node* y); // MUST call update_max after
    Node* rotate_left(Node* x);  // MUST call update_max after
    
    void query(Node* node, long long qLow, long long qHigh, 
               std::vector<Interval>& result) const;

    int height(Node* n) const;
    int bf(Node* n) const;
    bool verify_max(Node* n) const;
};
