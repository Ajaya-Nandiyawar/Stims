#pragma once

template <typename Key, typename Value>
class SplayTree {
public:
    void insert(Key k, Value v);
    Value* search(Key k);
};
