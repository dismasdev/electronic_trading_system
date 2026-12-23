
add_executable(HFT
    main.cpp
)

target_link_libraries(HFT
    PRIVATE
        hft_core
)

target_compile_options(HFT
    PRIVATE
        $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic>
)