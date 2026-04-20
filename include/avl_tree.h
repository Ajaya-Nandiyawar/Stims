#pragma once

template <typename Key, typename Value>
class AVLTree {
public:
    void insert(Key k, Value v);
    Value* search(Key k);
    void remove(Key k);
};
