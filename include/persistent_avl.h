#pragma once

template <typename Key, typename Value>
class PersistentAVL {
public:
    void insert(Key k, Value v);
    Value* search(Key k, int version);
};
