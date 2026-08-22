# src/memory/CMakeLists.txt

# Library target (Phase 0: stubs compile cleanly)
add_library(pie_memory STATIC
    block_allocator.cpp
    page_table.cpp
    physical_block_pool.cpp
)
target_include_directories(pie_memory PUBLIC ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(pie_memory PUBLIC pie_common)

# Test executable
add_executable(pie_memory_tests
    tests/test_block_allocator.cpp
    tests/test_page_table.cpp
)
target_include_directories(pie_memory_tests PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(pie_memory_tests PRIVATE pie_memory GTest::gtest_main)
gtest_discover_tests(pie_memory_tests)
