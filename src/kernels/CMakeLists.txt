# src/kernels/CMakeLists.txt
# Only built when CUDA is available (guarded in root CMakeLists.txt).

# Optional raw CUDA kernel variant (benchmark target only)
if(CMAKE_CUDA_COMPILER)
    add_library(pie_kernels_cuda STATIC paged_attention.cu)
    target_include_directories(pie_kernels_cuda PUBLIC ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(pie_kernels_cuda PUBLIC pie_common)
    set_target_properties(pie_kernels_cuda PROPERTIES
        CUDA_SEPARABLE_COMPILATION ON
    )
endif()
