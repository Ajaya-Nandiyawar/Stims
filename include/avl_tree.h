#pragma once

#include <shared_mutex>
#include <mutex>
#include <algorithm>

template <typename Key, typename Value>
class AVLTree {
public:
    void insert(Key k, Value v);
    Value* search(Key k);
    void remove(Key k);

private:
    struct Node {
        Key key;
        Value value;
        int height = 1;
        Node* left = nullptr;
        Node* right = nullptr;
        mutable std::shared_mutex mtx;

        Node(Key k, Value v) : key(k), value(v) {}
    };

    Node* root = nullptr;
    mutable std::shared_mutex root_mtx; // Protects only the 'root' pointer itself

    int height(Node* n) const { return n ? n->height : 0; }
    void update_height(Node* n) { if (n) n->height = std::max(height(n->left), height(n->right)) + 1; }
    
    Node* rotate_right(Node* y);
    Node* rotate_left(Node* x);
    Node* rebalance(Node* node);
    Node* insert(Node* node, Key k, Value v);
    Node* remove(Node* node, Key k, bool& success);
};

// Template implementation must be available to users
#include "../src/avl_tree.cpp"
