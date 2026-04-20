#pragma once

#include "fibonacci_heap.h"

template <typename T>
class PriorityQueue {
    FibonacciHeap<T> heap;
public:
    void enqueue(T item);
    T dequeue();
};
