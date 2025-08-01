cmake_minimum_required(VERSION 3.18)

# ---- Project ----
project(rng_and_stuff VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)  # Generate compile_commands.json for static analysis

# ---- Build Configuration ----
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

# ---- Source Files ----
file(GLOB_RECURSE SOURCES "src/*.cpp" "src/*.cxx" "src/*.cc")
file(GLOB_RECURSE HEADERS "src/*.h" "src/*.hpp" "src/*.hxx")

# ---- Main Executable ----
add_executable(${PROJECT_NAME} src/main.cpp)

# ---- Library (if you have multiple source files) ----
# Uncomment and modify as needed:
# add_library(${PROJECT_NAME}_lib ${SOURCES})
# target_include_directories(${PROJECT_NAME}_lib PUBLIC src)
# target_link_libraries(${PROJECT_NAME} ${PROJECT_NAME}_lib)

# ---- Tests ----
include(CTest)
enable_testing()

# Fetch GoogleTest
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.15.0.zip
  DOWNLOAD_EXTRACT_TIMESTAMP true
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Test executable
file(GLOB_RECURSE TEST_SOURCES "test/*.cpp" "test/*.cxx" "test/*.cc")
add_executable(${PROJECT_NAME}_tests ${TEST_SOURCES})
target_link_libraries(${PROJECT_NAME}_tests gtest_main)
target_include_directories(${PROJECT_NAME}_tests PRIVATE src)

add_test(NAME ${PROJECT_NAME}_tests COMMAND ${PROJECT_NAME}_tests)

# ---- Benchmarks ----
# Fetch Google Benchmark
FetchContent_Declare(
  googlebenchmark
  URL https://github.com/google/benchmark/archive/refs/tags/v1.8.3.zip
  DOWNLOAD_EXTRACT_TIMESTAMP true
)
set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googlebenchmark)

# Benchmark executable
file(GLOB_RECURSE BENCH_SOURCES "bench/*.cpp" "bench/*.cxx" "bench/*.cc")
add_executable(${PROJECT_NAME}_bench ${BENCH_SOURCES})
target_link_libraries(${PROJECT_NAME}_bench benchmark::benchmark)
target_include_directories(${PROJECT_NAME}_bench PRIVATE src)

# ---- Custom Targets ----
# Example: add more executables here
# add_executable(${PROJECT_NAME}_tool tools/tool.cpp)
# target_link_libraries(${PROJECT_NAME}_tool ${PROJECT_NAME}_lib)

# ---- Installation ----
install(TARGETS ${PROJECT_NAME} DESTINATION bin)

# ---- Packaging ----
set(CPACK_PACKAGE_NAME ${PROJECT_NAME})
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
include(CPack)
