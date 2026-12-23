add_executable(HFT_tests
    unit/order_book_test.cpp
)

target_link_libraries(HFT_tests
    PRIVATE
        hft_core
        GTest::gtest_main
)

include(GoogleTest)

gtest_discover_tests(HFT_tests)

# Compiler warnings
target_compile_options(HFT_tests
    PRIVATE
        $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall>
        $<$<CXX_COMPILER_ID:GNU,Clang>:-Wextra>
        $<$<CXX_COMPILER_ID:GNU,Clang>:-Wpedantic>
)