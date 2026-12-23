add_executable(HFT_benchmarks
    cpu/order_book_benchmark.cpp
)

target_link_libraries(HFT_benchmarks
    PRIVATE
        hft_core
        benchmark::benchmark
)

target_compile_options(HFT_benchmarks
    PRIVATE
        $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall>
        $<$<CXX_COMPILER_ID:GNU,Clang>:-Wextra>
        $<$<CXX_COMPILER_ID:GNU,Clang>:-Wpedantic>
        $<$<CXX_COMPILER_ID:GNU,Clang>:-march=native>
)

if(ipo_supported)
    set_property(
        TARGET HFT_benchmarks
        PROPERTY INTERPROCEDURAL_OPTIMIZATION TRUE
    )
endif()