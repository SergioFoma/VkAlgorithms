cmake_minimum_required(VERSION 3.11)

project(hw_8)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS -Wall)

# === download utilities ===
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
  FIND_PACKAGE_ARGS NAMES GTest CONFIG
)
FetchContent_MakeAvailable(googletest)

# prefix sums
add_executable(prefix_sums)
target_sources(prefix_sums PRIVATE main.cpp)
target_include_directories(prefix_sums PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# tests
include(GoogleTest)
add_executable(unit_tests)
target_sources(unit_tests PRIVATE unit_tests.cpp)
target_include_directories(unit_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(unit_tests PRIVATE GTest::gtest_main)

enable_testing()
gtest_discover_tests(unit_tests)
