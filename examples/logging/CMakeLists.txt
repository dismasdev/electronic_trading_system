add_executable(logging 
   logging_examples/LoggingExample.cpp
)

target_link_libraries(logging
   PRIVATE hft_core 
)