#pragma once

#include <vector>

struct Interval {
    int low, high;
};

class IntervalTree {
public:
    void insert(Interval i);
    std::vector<Interval> query(Interval i);
};
