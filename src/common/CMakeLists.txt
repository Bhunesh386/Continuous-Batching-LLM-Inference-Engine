# src/common/CMakeLists.txt
# Header-only common library — types.h and logging.h, no .cpp compilation unit needed.

add_library(pie_common INTERFACE)
target_include_directories(pie_common INTERFACE ${CMAKE_SOURCE_DIR}/src)
