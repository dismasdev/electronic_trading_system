#pragma once 
#include <chrono>
#include <cstdint>
#include <ctime>
#include <string>

namespace hft::time {
    typedef int64_t Nanos;

    constexpr Nanos NANOS_TO_MICROS = 1000;
    constexpr Nanos MICROS_TO_MILLIS = 1000;
    constexpr Nanos MILLIS_TO_SECS = 1000;
    constexpr Nanos NANOS_TO_MILLIS = NANOS_TO_MICROS * MICROS_TO_MILLIS;
    constexpr Nanos NANOS_TO_SECS = NANOS_TO_MILLIS * MILLIS_TO_SECS;
    // wall-clock timestamp in nanoseconds since unix epoch
    inline Nanos getCurrentNanos() noexcept {
        return std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
    }
    
    // Monotonic timestamp for latency measurements
    inline Nanos getSteadyNanos() noexcept{
        return std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
    }

    // Human-readable local time.
    inline std::string getCurrentTimeStr() {

        const auto now = std::chrono::system_clock::now();

        const auto time = std::chrono::system_clock::to_time_t(now);

        std::tm local_time{};

        if (localtime_r(&time, &local_time) == nullptr) {
            throw std::runtime_error("Failed to convert local time");
        }

        char buffer[32];

        if (std::strftime(
                buffer,
                sizeof(buffer),
                "%Y-%m-%d %H:%M:%S",
                &local_time
            ) == 0) {
            throw std::runtime_error("Failed to format time");
        }

        return std::string(buffer);
    }
    


}