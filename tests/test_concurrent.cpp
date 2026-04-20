#include <gtest/gtest.h>
#include <thread>
#include <atomic>
#include <string>
#include <vector>
#include "stims_engine.h"

TEST(Concurrent, SimultaneousReservation) {
    STIMSEngine engine;
    InventoryItem item{"SKU-01", "Widget", "A", 100, 9.99, 50.0};
    engine.add_item(item);
    
    std::atomic<int> success_count{0};
    auto try_reserve = [&]() {
        std::string rid;
        // Both threads try the SAME time window [1000, 2000]
        bool ok = engine.reserve("SKU-01", 1000, 2000, rid);
        if (ok) {
            success_count.fetch_add(1);
        }
    };
    
    std::thread t1(try_reserve), t2(try_reserve);
    t1.join();
    t2.join();
    
    // Exactly ONE must win because of the internal mutex in reserve()
    EXPECT_EQ(success_count.load(), 1);
}

TEST(Concurrent, DualThreadInsert) {
    STIMSEngine engine;
    
    auto insert_range = [&](int from, int to) {
        for (int i = from; i < to; ++i) {
            InventoryItem item{"SKU-" + std::to_string(i), "Item", "A", 10, 1.0, 50.0};
            engine.add_item(item);
        }
    };
    
    // Thread 1 inserts 0-499, Thread 2 inserts 500-999
    std::thread t1(insert_range, 0, 500);
    std::thread t2(insert_range, 500, 1000);
    
    t1.join();
    t2.join();
    
    // Verify both ends of the insertion range
    EXPECT_TRUE(engine.get_item("SKU-0").has_value());
    EXPECT_TRUE(engine.get_item("SKU-999").has_value());
    
    // Optional: Verify total count
    auto allItems = engine.getAllItems();
    EXPECT_EQ(allItems.size(), 1000u);
}
