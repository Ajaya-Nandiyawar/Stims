#pragma once

#include <string>
#include <vector>
#include <mutex>
#include <optional>
#include <map>
#include "inventory_item.h"
#include "reservation.h"
#include "interval_tree.h"

class STIMSEngine {
public:
    // Item Management
    void add_item(const InventoryItem& item);
    void remove_item(const std::string& sku_id);
    std::optional<InventoryItem> get_item(const std::string& sku_id);
    std::vector<InventoryItem> getAllItems();

    // Reservation Management
    bool reserve(const std::string& sku_id, 
                 long long from_ts, long long to_ts, 
                 std::string& out_reservation_id);
    
    bool cancel_reservation(const std::string& reservation_id);
    
    std::vector<Interval> get_conflicts(const std::string& sku_id, 
                                       long long from_ts, long long to_ts);

private:
    // Inventory Store
    std::map<std::string, InventoryItem> item_store;
    std::mutex item_mtx;

    // Reservation Store
    IntervalTree reservation_store;
    std::mutex interval_mtx;
    int reservation_counter = 0;
};
