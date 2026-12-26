# examples of lock free queues.
add_executable(test_lf_queue 
   lf_queues_examples/lf_queue1.cpp
)

target_link_libraries(test_lf_queue 
  PRIVATE  hft_core
)