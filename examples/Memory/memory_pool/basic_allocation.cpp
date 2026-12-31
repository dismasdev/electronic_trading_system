
#include <iostream>
#include "hft/utils/memory_pools/memory_pool.hpp"

struct Order {
    int order_id;
    double price;
    int quantity;

    Order(int id, double p, int q)
        : order_id(id), price(p), quantity(q)
    {
        std::cout << "Order constructed: " << order_id << '\n';
    }

    ~Order()
    {
        std::cout << "Order destroyed: " << order_id << '\n';
    }
};

int main()
{
    // Create a memory pool capable of holding 3 Order objects.
    hft::memory_pool::MemPool<Order> pool(3);

    // Allocate and construct two Order objects.
    Order* order1 = pool.allocate(101, 150.50, 10);
    Order* order2 = pool.allocate(102, 151.25, 20);
    static_cast<void>(pool.allocate(103, 152.00, 30));
    pool.deallocate(order2);
    static_cast<void>(pool.allocate(104, 153.00, 40));
    
    


    // Display allocated objects.
    std::cout << "\nAllocated orders:\n";

    std::cout << "Order ID: " << order1->order_id
              << ", Price: " << order1->price
              << ", Quantity: " << order1->quantity << '\n';

    std::cout << "Order ID: " << order2->order_id
              << ", Price: " << order2->price
              << ", Quantity: " << order2->quantity << '\n';

    // Return the objects' storage to the pool.
    pool.deallocate(order1);
    pool.deallocate(order2);

    return 0;
}
