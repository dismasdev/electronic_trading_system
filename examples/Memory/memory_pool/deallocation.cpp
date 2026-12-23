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
    hft::memory_pool::MemPool<Order> pool(3);

    std::cout << "\n--- Experiment 1: Allocate three orders ---\n";

    Order* order1 = pool.allocate(101, 150.50, 10);
    Order* order2 = pool.allocate(102, 151.25, 20);
    Order* order3 = pool.allocate(103, 152.00, 30);

    std::cout << "\n--- Experiment 2: Deallocate middle order ---\n";

    pool.deallocate(order2);

    std::cout << "\n--- Experiment 3: Allocate into freed storage ---\n";

    Order* order4 = pool.allocate(104, 153.00, 40);

    std::cout << "Order 2 address: "
              << static_cast<void*>(order2) << '\n';

    std::cout << "Order 4 address: "
              << static_cast<void*>(order4) << '\n';

    std::cout << "Address reused: "
              << std::boolalpha << (order2 == order4) << '\n';

    std::cout << "\n--- Experiment 4: Deallocate first order ---\n";

    pool.deallocate(order1);

    std::cout << "\n--- Experiment 5: Deallocate last order ---\n";

    pool.deallocate(order3);

    std::cout << "\n--- Experiment 6: Deallocate remaining order ---\n";

    pool.deallocate(order4);

    std::cout << "\nAll orders have been deallocated.\n";

    return 0;
}
