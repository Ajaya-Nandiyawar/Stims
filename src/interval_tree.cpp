#include "interval_tree.h"
#include <algorithm>

int IntervalTree::height(Node* n) const {
    return n ? n->height : 0;
}

int IntervalTree::bf(Node* n) const {
    return n ? height(n->left) - height(n->right) : 0;
}

void IntervalTree::update_max(Node* n) {
    if (!n) return;
    n->max_high = n->interval.high;
    if (n->left && n->left->max_high > n->max_high) {
        n->max_high = n->left->max_high;
    }
    if (n->right && n->right->max_high > n->max_high) {
        n->max_high = n->right->max_high;
    }
}

IntervalTree::Node* IntervalTree::rotate_right(Node* y) {
    Node* x = y->left;
    y->left = x->right;
    x->right = y;

    y->height = std::max(height(y->left), height(y->right)) + 1;
    x->height = std::max(height(x->left), height(x->right)) + 1;

    update_max(y); // FIRST
    update_max(x); // SECOND
    return x;
}

IntervalTree::Node* IntervalTree::rotate_left(Node* x) {
    Node* y = x->right;
    x->right = y->left;
    y->left = x;

    x->height = std::max(height(x->left), height(x->right)) + 1;
    y->height = std::max(height(y->left), height(y->right)) + 1;

    update_max(x); // FIRST
    update_max(y); // SECOND
    return y;
}

IntervalTree::Node* IntervalTree::rebalance(Node* node) {
    if (!node) return nullptr;

    node->height = std::max(height(node->left), height(node->right)) + 1;
    int balance = bf(node);

    // Left Heavy
    if (balance > 1) {
        if (bf(node->left) < 0) {
            node->left = rotate_left(node->left);
        }
        return rotate_right(node);
    }
    // Right Heavy
    if (balance < -1) {
        if (bf(node->right) > 0) {
            node->right = rotate_right(node->right);
        }
        return rotate_left(node);
    }

    update_max(node);
    return node;
}

void IntervalTree::insert(const Interval& interval) {
    root = insert(root, interval);
}

IntervalTree::Node* IntervalTree::insert(Node* node, const Interval& iv) {
    if (!node) {
        return new Node(iv);
    }

    if (iv.low < node->interval.low) {
        node->left = insert(node->left, iv);
    } else {
        node->right = insert(node->right, iv);
    }

    update_max(node);
    return rebalance(node);
}

bool IntervalTree::remove(const std::string& reservation_id) {
    bool success = false;
    root = remove(root, reservation_id, success);
    return success;
}

IntervalTree::Node* IntervalTree::remove(Node* node, const std::string& reservation_id, bool& success) {
    if (!node) return nullptr;

    if (node->interval.reservation_id == reservation_id) {
        success = true;
        if (!node->left || !node->right) {
            Node* temp = node->left ? node->left : node->right;
            delete node;
            return temp;
        } else {
            Node* temp = node->right;
            while (temp->left) temp = temp->left;
            node->interval = temp->interval;
            node->right = remove(node->right, temp->interval.reservation_id, success);
        }
    } else {
        // Full search since BST is ordered by 'low', but the specific ID could be anywhere
        node->left = remove(node->left, reservation_id, success);
        if (!success) {
            node->right = remove(node->right, reservation_id, success);
        }
    }

    if (!node) return nullptr;

    update_max(node);
    return rebalance(node);
}

void IntervalTree::query(Node* node, long long qLow, long long qHigh, std::vector<Interval>& result) const {
    if (!node) return;
    
    // PRUNING: if the maximum high in this subtree is less than the query low,
    // then no interval in this subtree can possibly overlap.
    if (node->max_high < qLow) return;

    // Check actual overlap: [Low1, High1] overlaps [Low2, High2] if Low1 <= High2 AND High1 >= Low2
    if (node->interval.low <= qHigh && node->interval.high >= qLow) {
        result.push_back(node->interval);
    }

    query(node->left, qLow, qHigh, result);
    query(node->right, qLow, qHigh, result);
}

std::vector<Interval> IntervalTree::query_overlap(long long qLow, long long qHigh) const {
    std::vector<Interval> result;
    query(root, qLow, qHigh, result);
    return result;
}

bool IntervalTree::has_overlap(long long qLow, long long qHigh) const {
    std::vector<Interval> result;
    query(root, qLow, qHigh, result);
    return !result.empty();
}

bool IntervalTree::verify_invariants() const {
    return verify_max(root);
}

bool IntervalTree::verify_max(Node* n) const {
    if (!n) return true;
    long long expected = n->interval.high;
    if (n->left) expected = std::max(expected, n->left->max_high);
    if (n->right) expected = std::max(expected, n->right->max_high);
    
    if (n->max_high != expected) return false;
    return verify_max(n->left) && verify_max(n->right);
}
