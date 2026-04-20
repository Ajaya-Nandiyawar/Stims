#pragma once
#include <string>

struct Interval {
    long long low; // Unix timestamp seconds
    long long high;
    std::string sku_id;
    std::string reservation_id;
};
