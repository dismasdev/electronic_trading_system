# Electronic Trading System

A C++23 electronic trading system project focused on exploring low-latency systems programming, concurrency, memory management, and performance engineering.

The project is a practical learning and engineering effort aimed at understanding the fundamentals behind performance-critical software.

## Project Goals

- Explore low-latency C++ programming techniques.
- Understand concurrency and synchronization.
- Implement efficient data structures and memory management utilities.
- Develop reusable systems programming utilities.
- Investigate performance profiling and optimization on Linux.
- Build a foundation for an electronic trading system.

## Technologies

- **Language:** C++23
- **Compiler:** Clang
- **Build system:** CMake
- **Build tool:** Ninja
- **Testing:** GoogleTest
- **Benchmarking:** Google Benchmark
- **Development environment:** Linux

## Components

The project is being developed incrementally.

| Component | Description | Status |
|---|---|---|
| Logging | Asynchronous logging infrastructure | In progress |
| Lock-free queue | Queue implementations and atomic operations | In progress |
| Memory management | Custom memory pool utilities | In progress |
| Threading | Thread management utilities | In progress |
| Time utilities | High-resolution time and conversions | In progress |
| Socket programming | Network communication utilities | In progress |
| Testing infrastructure | Automated component testing | Planned |
| Performance analysis | Benchmarking and profiling | Planned |

*Component statuses will be updated as development progresses.*

## Project Structure

```text
electronic_trading_system/
├── benchmarks/
├── cmake/
├── examples/
├── include/
│   └── hft/
├── lib/
├── src/
├── tests/
└── CMakeLists.txt
```

## Building

The project uses CMake and Ninja.

```bash
cmake -S . -B build -G Ninja \
    -DCMAKE_BUILD_TYPE=Debug \
    -DCMAKE_CXX_COMPILER=clang++

cmake --build build -j$(nproc)
```

## Development Focus

Some of the concepts being explored include:

- Atomic operations and compare-and-exchange (CAS).
- Memory ordering and synchronization.
- Lock-free data structures.
- Resource ownership and RAII.
- Asynchronous processing.
- Cache efficiency and CPU performance.
- Static analysis and runtime sanitizers.
- Linux performance profiling.

## Roadmap

- [ ] Complete the core systems programming utilities.
- [ ] Finish socket programming utilities.
- [ ] Add comprehensive GoogleTest coverage.
- [ ] Validate memory safety and concurrency correctness.
- [ ] Integrate static analysis and sanitizers.
- [ ] Develop performance benchmarks.
- [ ] Profile and optimize performance using Linux `perf`.
- [ ] Continue developing the electronic trading system.

## Project Status

This project is actively under development. Components are being implemented, reviewed, tested, and improved incrementally.

It is currently an educational and engineering project, not a production-ready trading platform.

## Author

**Emmanuel Dismas**

GitHub: [@dismasdev](https://github.com/dismasdev)