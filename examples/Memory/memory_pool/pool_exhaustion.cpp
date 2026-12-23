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

    Order* order1 = pool.allocate(101, 150,50);
    Order* order2 = pool.allocate(102, 151,25);
    Order* order3 = pool.allocate(103, 152,00);

    std::cout << "\nPool exhausted.\n";

    pool.deallocate(order2);

    std::cout << "\nAllocated storage becomes available again.\n";

    Order* order4 = pool.allocate(104, 153,20);

    std::cout << "Successfully allocated order: "
              << order4->order_id << '\n';

    pool.deallocate(order1);
    pool.deallocate(order3);
    pool.deallocate(order4);

    return 0;
}