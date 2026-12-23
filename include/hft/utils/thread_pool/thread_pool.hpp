#pragma once

#include <iostream>
#include <pthread.h>
#include <sched.h>
#include <string>
#include <thread>
#include <unistd.h>
#include<sys/syscall.h>
#include <utility>
#include <future>
#include<functional>

namespace hft::thread_pool {


inline auto setThreadCore(int core_id) noexcept {
    if (core_id < 0 || core_id >= CPU_SETSIZE) return false;
    cpu_set_t cpuset;
    CPU_ZERO(&cpuset);
    CPU_SET(core_id, &cpuset);

    return (pthread_setaffinity_np(pthread_self(), sizeof (cpu_set_t), &cpuset) == 0);
}

template <typename F, typename... A>
std::unique_ptr<std::thread> createAndStartThread(int core_id, std::string name,
                                                  F &&func, A &&...args) {
    std::promise<bool> started;
    auto result = started.get_future();

    auto t = std::make_unique<std::thread>(
        [core_id, name = std::move(name), started = std::move(started),
         func = std::forward<F>(func),
         ... args = std::forward<A>(args)]() mutable {
            if (core_id >= 0 && !setThreadCore(core_id)) {
                std::cerr << "Failed to pin " << name << " to core " << core_id << '\n';
                started.set_value(false);
                return;
            }
            started.set_value(true);
            std::invoke(std::move(func), std::move(args)...);
        });

    if (!result.get()) {
        t->join();
        return nullptr;
    }
    return t;
}

}