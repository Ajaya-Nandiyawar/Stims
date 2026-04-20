#include "stims_engine.h"
#include <mutex>
#include <string>
#include <optional>

void STIMSEngine::add_item(const InventoryItem& item) {
    std::unique_lock<std::mutex> lk(item_mtx);
    item_store[item.sku_id] = item;
}

void STIMSEngine::remove_item(const std::string& sku_id) {
    std::unique_lock<std::mutex> lk(item_mtx);
    item_store.erase(sku_id);
}

std::optional<InventoryItem> STIMSEngine::get_item(const std::string& sku_id) {
    std::unique_lock<std::mutex> lk(item_mtx);
    auto it = item_store.find(sku_id);
    if (it != item_store.end()) {
        return it->second;
    }
    return std::nullopt;
}

std::vector<InventoryItem> STIMSEngine::getAllItems() {
    std::unique_lock<std::mutex> lk(item_mtx);
    std::vector<InventoryItem> result;
    for (const auto& pair : item_store) {
        result.push_back(pair.second);
    }
    return result;
}

bool STIMSEngine::reserve(const std::string& sku_id,
                         long long from_ts, long long to_ts,
                         std::string& out_reservation_id) {
    std::unique_lock<std::mutex> lk(interval_mtx);
    
    if (reservation_store.has_overlap(from_ts, to_ts)) {
        return false;
    }
    
    out_reservation_id = "RES-" + std::to_string(++reservation_counter);
    Interval iv{from_ts, to_ts, sku_id, out_reservation_id};
    reservation_store.insert(iv);
    
    return true;
}

bool STIMSEngine::cancel_reservation(const std::string& reservation_id) {
    std::unique_lock<std::mutex> lk(interval_mtx);
    return reservation_store.remove(reservation_id);
}

std::vector<Interval> STIMSEngine::get_conflicts(const std::string& sku_id, 
                                                long long from_ts, long long to_ts) {
    std::unique_lock<std::mutex> lk(interval_mtx);
    return reservation_store.query_overlap(from_ts, to_ts);
}
