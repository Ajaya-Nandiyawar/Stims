#pragma once
#include <string>

struct InventoryItem {
    std::string sku_id; // unique key, e.g. 'SKU-0042'
    std::string name;
    std::string category; // e.g. 'electronics', 'grocery'
    int quantity;
    double price;
    double restock_score; // 0.0-100.0, higher = more urgent

    bool operator<(const InventoryItem& o) const { return sku_id < o.sku_id; }
    bool operator==(const InventoryItem& o) const { return sku_id == o.sku_id; }
};
