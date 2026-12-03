cmake_minimum_required(VERSION 3.11)

project(hw_7)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# === download utilities ===
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
  FIND_PACKAGE_ARGS NAMES GTest CONFIG
)
FetchContent_MakeAvailable(googletest)

# ==== main ===
add_executable(graphs)
target_compile_options(graphs PRIVATE -Wall -O2)
target_sources(graphs PRIVATE main.cpp)
target_include_directories(graphs PRIVATE ${CURRENT_CMAKE_SOURCE_DIR})

# ==== tests ====
include(GoogleTest)
add_executable(unit_tests)
target_compile_options(unit_tests PRIVATE -Wall -O2)
target_sources(unit_tests PRIVATE unit_tests.cpp)
target_include_directories(unit_tests PRIVATE ${CURRENT_CMAKE_SOURCE_DIR})
target_link_libraries(unit_tests PRIVATE GTest::gtest_main)

enable_testing() # enabling testing support for current and nested directories
gtest_discover_tests(unit_tests) # automatic registration of each suite case
