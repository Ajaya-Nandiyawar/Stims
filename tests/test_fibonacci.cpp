#include <gtest/gtest.h>
#include "fibonacci_heap.h"

TEST(FibonacciHeapTest, BasicPushPop) {
    FibonacciHeap<int> heap;
    heap.push(10);
    ASSERT_EQ(heap.top(), 10);
}
