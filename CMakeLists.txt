cmake_minimum_required(VERSION 3.20)
project(paged_infer_engine VERSION 0.1.0 LANGUAGES CXX)

# ─── C++ Standard ────────────────────────────────────────────────────────────
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ─── Compiler warnings ───────────────────────────────────────────────────────
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# ─── Build type defaults ─────────────────────────────────────────────────────
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug" CACHE STRING "Build type" FORCE)
endif()
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")

# ─── Optional CUDA support ───────────────────────────────────────────────────
include(CheckLanguage)
check_language(CUDA)
if(CMAKE_CUDA_COMPILER)
    enable_language(CUDA)
    set(CMAKE_CUDA_STANDARD 17)
    set(CMAKE_CUDA_STANDARD_REQUIRED ON)
    # Ampere and newer (sm_80+); also include Turing (sm_75) for broader compat
    set(CMAKE_CUDA_ARCHITECTURES "75;80;86;89;90")
    message(STATUS "CUDA enabled — architectures: ${CMAKE_CUDA_ARCHITECTURES}")
    add_compile_definitions(PIE_CUDA_AVAILABLE=1)
else()
    message(STATUS "CUDA compiler NOT found — building CPU-only. Kernel benchmarks disabled.")
endif()

# ─── Third-party: Google Test (fetched at configure time) ────────────────────
include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.14.0
)
# Prevent GTest from overriding our CXX flags
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)
enable_testing()
include(GoogleTest)

# ─── pybind11 (for the Python bindings module) ───────────────────────────────
find_package(pybind11 QUIET)
if(pybind11_FOUND)
    message(STATUS "pybind11 found — bindings module will be built")
else()
    message(STATUS "pybind11 NOT found — skipping bindings module (install via poetry)")
endif()

# ─── Subdirectories (one CMakeLists per src/ module) ─────────────────────────
add_subdirectory(src/common)
add_subdirectory(src/memory)
add_subdirectory(src/scheduler)

if(CMAKE_CUDA_COMPILER)
    add_subdirectory(src/kernels)
else()
    message(STATUS "Skipping src/kernels — CUDA not available")
endif()

if(pybind11_FOUND)
    add_subdirectory(src/bindings)
else()
    message(STATUS "Skipping src/bindings — pybind11 not available")
endif()

# ─── Summary ─────────────────────────────────────────────────────────────────
message(STATUS "")
message(STATUS "=== paged-infer-engine configuration summary ===")
message(STATUS "  C++ standard   : ${CMAKE_CXX_STANDARD}")
message(STATUS "  CUDA support   : ${CMAKE_CUDA_COMPILER}")
message(STATUS "  Build type     : ${CMAKE_BUILD_TYPE}")
message(STATUS "  GTest          : available (FetchContent)")
message(STATUS "  pybind11       : ${pybind11_FOUND}")
message(STATUS "=================================================")
