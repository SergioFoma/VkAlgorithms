cmake_minimum_required(VERSION 3.11)

project(hw_6)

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
add_executable(dynamic_prog)
target_compile_options(dynamic_prog PRIVATE -Wall -O2)
target_sources(dynamic_prog PRIVATE main.cpp)
target_include_directories(dynamic_prog PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# ==== tests ====
include(GoogleTest)
add_executable(unit_tests)
target_compile_options(unit_tests PRIVATE -Wall -O2)
target_sources(unit_tests PRIVATE unit_tests.cpp)
target_include_directories(unit_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(unit_tests PRIVATE GTest::gtest_main)

enable_testing()
gtest_discover_tests(unit_tests)
