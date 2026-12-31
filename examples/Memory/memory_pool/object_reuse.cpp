#include <iostream>
#include "hft/utils/memory_pools/memory_pool.hpp"

struct Order {
    int order_id;
    double price;
    int quantity;

    Order(int id, double p, int q)
        : order_id(id), price(p), quantity(q)
    {
        std::cout << "Constructed Order: " << order_id << '\n';
    }

    ~Order()
    {
        std::cout << "Destroyed Order: " << order_id << '\n';
    }
};

int main()
{
    hft::memory_pool::MemPool<Order> pool(2);

    std::cout << "\n=== Experiment 1: Initial allocation ===\n";

    Order* order1 = pool.allocate(101, 150.50, 10);
    Order* order2 = pool.allocate(102, 151.25, 20);

    std::cout << "Order 1 address: "
              << static_cast<void*>(order1) << '\n';

    std::cout << "Order 2 address: "
              << static_cast<void*>(order2) << '\n';


    std::cout << "\n=== Experiment 2: Reuse first slot ===\n";

    // Save the address before ending order1's lifetime.
    const void* first_slot = static_cast<const void*>(order1);

    pool.deallocate(order1);

    Order* order3 = pool.allocate(103, 152.00, 30);

    std::cout << "Previous address: " << first_slot << '\n';

    std::cout << "New object address: "
              << static_cast<void*>(order3) << '\n';

    std::cout << "Storage reused: "
              << std::boolalpha
              << (first_slot == static_cast<void*>(order3))
              << '\n';


    std::cout << "\n=== Experiment 3: Reuse the same slot again ===\n";

    const void* second_slot = static_cast<const void*>(order3);
    pool.deallocate(order3);

    Order* order4 = pool.allocate(104, 153.00, 40);

    std::cout << "Previous address: " << second_slot << '\n';

    std::cout << "New object address: "
              << static_cast<void*>(order4) << '\n';

    std::cout << "Storage reused again: "
              << (second_slot == static_cast<void*>(order4))
              << '\n';


    std::cout << "\n=== Experiment 4: Reuse multiple slots ===\n";

    // Free the second slot.
    pool.deallocate(order2);

    Order* order5 = pool.allocate(105, 154.00, 50);

    std::cout << "Order 5 address: "
              << static_cast<void*>(order5) << '\n';


    std::cout << "\n=== Experiment 5: Cleanup ===\n";

    pool.deallocate(order4);
    pool.deallocate(order5);

    std::cout << "All objects have been deallocated.\n";

    return 0;
}