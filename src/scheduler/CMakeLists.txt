# src/scheduler/CMakeLists.txt

add_library(pie_scheduler STATIC
    continuous_batcher.cpp
    priority_queue.cpp
)
target_include_directories(pie_scheduler PUBLIC ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(pie_scheduler PUBLIC pie_common pie_memory)

add_executable(pie_scheduler_tests
    tests/test_batcher_scheduling.cpp
    tests/test_priority_queue_concurrency.cpp
)
target_include_directories(pie_scheduler_tests PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(pie_scheduler_tests PRIVATE pie_scheduler GTest::gtest_main)
gtest_discover_tests(pie_scheduler_tests)
