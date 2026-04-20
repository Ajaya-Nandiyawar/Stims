cmake_minimum_required(VERSION 3.20)
project(STIMS VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Compile options
add_compile_options(-Wall -Wextra -O2)

# Fetch GTest
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/v1.14.0.tar.gz
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Sources for library
file(GLOB STIMS_LIB_SOURCES "src/*.cpp")
list(REMOVE_ITEM STIMS_LIB_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp")

add_library(stims_lib ${STIMS_LIB_SOURCES})
target_include_directories(stims_lib PUBLIC include)

# Main executable
add_executable(stims src/main.cpp)
target_link_libraries(stims stims_lib)

# Tests
enable_testing()
file(GLOB TEST_SOURCES "tests/*.cpp")
add_executable(stims_tests ${TEST_SOURCES})
target_link_libraries(stims_tests stims_lib GTest::gtest_main)
gtest_discover_tests(stims_tests)
