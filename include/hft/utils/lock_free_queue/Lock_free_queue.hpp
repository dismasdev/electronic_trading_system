#pragma once

#include <cstddef>
#include <string>
#include<vector>
#include <atomic>
#include <stdexcept>
#include "hft/utils/assertions/asserts_helpers.hpp"


namespace hft::lf_queue{
    template<typename T>
    class LF_Queue final {
        private:
          std::vector<T> container;
          std::atomic<size_t>next_write_index = {0};
          std::atomic<size_t>next_read_index = {0};
          std::atomic<size_t> num_elements = {0};
        public:
        explicit LF_Queue(std::size_t num_elems) : container(num_elems){}
        LF_Queue() = delete;
        LF_Queue(const LF_Queue&) =delete;
        LF_Queue(LF_Queue&&) =delete;
        LF_Queue& operator=(const LF_Queue&) =delete;
        LF_Queue& operator=(LF_Queue&&) =delete;

        auto getNextToWrite()noexcept{
            const auto index = next_write_index.load(std::memory_order_relaxed);
            return &container[index];
        }
        auto updateWriteIndex()noexcept{
            next_write_index = (next_write_index + 1) % container.size();
            num_elements++;
            
        }

        auto getNextToRead()const noexcept -> const T* {
            return (next_read_index == next_write_index) ? nullptr : &container[next_read_index];
        }

        auto updateReadIndex()noexcept{
             if (num_elements.load(std::memory_order_relaxed) == 0) {
                 hft::assertions::FATAL("Attempted to read from an empty queue");
               return;
            }

            next_read_index.store(
                  (next_read_index.load(std::memory_order_relaxed) + 1) % container.size(),std::memory_order_relaxed
                );

            num_elements.fetch_sub(1, std::memory_order_relaxed);
            }

        auto size()const noexcept {
          return num_elements.load(); 
        }
          
    };

}




namespace hft::lf_queue {

template <typename T>
class LF_Queue2 final {

private:

    // Fixed-size circular buffer
    std::vector<T> container;

    const std::size_t capacity;

    // Separate cache lines to reduce false sharing
    alignas(64) std::atomic<std::size_t> next_write_index{0};

    alignas(64) std::atomic<std::size_t> next_read_index{0};

public:

    explicit LF_Queue2(std::size_t num_elems)
        : container(num_elems),
          capacity(num_elems)
    {
        if (num_elems == 0) {
            throw std::invalid_argument(
                "Queue capacity cannot be zero"
            );
        }
    }

    LF_Queue2() = delete;

    LF_Queue2(const LF_Queue2&) = delete;
    LF_Queue2(LF_Queue2&&) = delete;

    LF_Queue2& operator=(const LF_Queue2&) = delete;
    LF_Queue2& operator=(LF_Queue2&&) = delete;

    // Add an element to the queue
    template <typename U>
    bool push(U&& item) noexcept(
        std::is_nothrow_assignable_v<T&, U&&>
    )
    {
        const auto write_index =
            next_write_index.load(std::memory_order_relaxed);

        const auto next_index =
            (write_index + 1) % capacity;

        // Check whether the queue is full
        if (next_index ==
            next_read_index.load(std::memory_order_acquire)) {
            return false;
        }

        container[write_index] = std::forward<U>(item);

        // Publish the element
        next_write_index.store(
            next_index,
            std::memory_order_release
        );

        return true;
    }

    // Retrieve and remove an element
    bool pop(T& result) noexcept(
        std::is_nothrow_copy_assignable_v<T>
    )
    {
        const auto read_index =
            next_read_index.load(std::memory_order_relaxed);

        // Check whether the queue is empty
        if (read_index ==
            next_write_index.load(std::memory_order_acquire)) {
            return false;
        }

        result = container[read_index];

        const auto next_index =
            (read_index + 1) % capacity;

        // Publish the consumed slot
        next_read_index.store(
            next_index,
            std::memory_order_release
        );

        return true;
    }

    // Check whether the queue is empty
    bool empty() const noexcept
    {
        return next_read_index.load(std::memory_order_relaxed) ==
               next_write_index.load(std::memory_order_relaxed);
    }

    // Approximate size; concurrent observations aren't a snapshot
    std::size_t size() const noexcept
    {
        const auto write =
            next_write_index.load(std::memory_order_acquire);

        const auto read =
            next_read_index.load(std::memory_order_acquire);

        return (write + capacity - read) % capacity;
    }

    // Maximum usable elements
    std::size_t max_size() const noexcept
    {
        return capacity - 1;
    }

};

}
