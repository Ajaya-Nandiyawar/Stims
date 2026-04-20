# STIMS Architecture

## System Overview
The Smart Tiered Inventory Management System (STIMS) uses a multi-layered approach to handle large-scale inventory operations.

## Data Structures Used
- **AVL Tree**: Fast lookups for primary inventory index.
- **Splay Tree**: Optimized access for frequently accessed items.
- **Interval Tree**: Resource reservation management.
- **Fibonacci Heap**: Priority handling for restocking events.
- **B+ Tree**: Simulation of disk-based storage.
- **Persistent AVL**: Historical auditing and versioning of item states.
