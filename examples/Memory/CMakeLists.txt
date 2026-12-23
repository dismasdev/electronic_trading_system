# Memory pool examples
add_executable(basic_allocation
   memory_pool/basic_allocation.cpp  
)

add_executable(deallocation
   memory_pool/deallocation.cpp
)

add_executable(pool_exhaustion
  memory_pool/pool_exhaustion.cpp
)

add_executable(object_reuse
  memory_pool/object_reuse.cpp
)

add_executable(custom_example
   memory_pool/custom_example.cpp
)


# Link project headers and shared dependencies

target_link_libraries(basic_allocation PRIVATE hft_core)
target_link_libraries(deallocation PRIVATE hft_core)
target_link_libraries(pool_exhaustion PRIVATE hft_core)
target_link_libraries(object_reuse PRIVATE hft_core)
target_link_libraries(custom_example PRIVATE hft_core)