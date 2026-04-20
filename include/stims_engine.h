#pragma once

#include "inventory_item.h"
#include <vector>

class STIMSEngine {
public:
    void addItem(const InventoryItem& item);
    void removeItem(int id);
    std::vector<InventoryItem> getAllItems();
};
