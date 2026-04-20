#pragma once

template <typename T>
class FibonacciHeap {
public:
    void push(T val);
    T top() const;
    void pop();
};
