# src/bindings/CMakeLists.txt
# pybind11 bindings module — only built if pybind11 is found (guarded in root CMakeLists).

pybind11_add_module(_pie_core MODULE pybind_module.cpp)
target_include_directories(_pie_core PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(_pie_core PRIVATE pie_common pie_memory pie_scheduler)

# Install the .so next to the Python package source so `import _pie_core` works
# without a separate install step during development.
set_target_properties(_pie_core PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/src/paged_infer_engine
)
