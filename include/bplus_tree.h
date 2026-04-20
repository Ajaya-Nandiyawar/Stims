#pragma once

template <typename Key, typename Value>
class BPlusTree {
public:
    void insert(Key k, Value v);
    Value* search(Key k);
};
