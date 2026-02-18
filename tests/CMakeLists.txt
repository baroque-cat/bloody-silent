# CMakeLists.txt for unit tests
cmake_minimum_required(VERSION 3.10)

# Enable testing
enable_testing()

# Find GTest
find_package(GTest REQUIRED)
find_package(Threads REQUIRED)

# Include directories
include_directories(${CMAKE_SOURCE_DIR})
include_directories(${CMAKE_SOURCE_DIR}/..)

# Test sources
set(TEST_SOURCES
    test_simplemouse.cpp
    MockUsbDevice.h
    # MockUsbDevice is header-only, no .cpp
)

# Create test executable
add_executable(simplemouse_tests test_simplemouse.cpp)

# Link with GTest and required libraries
target_link_libraries(simplemouse_tests
    GTest::gtest
    GTest::gtest_main
    Threads::Threads
)

# Link with our own SimpleMouse implementation (but not main or LibUsbDriver)
target_sources(simplemouse_tests PRIVATE ../SimpleMouse.cpp)

# Add test
add_test(NAME simplemouse_tests COMMAND simplemouse_tests)

# Sanitizers support for tests
if(SANITIZE)
    target_compile_options(simplemouse_tests PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer -g)
    target_link_options(simplemouse_tests PRIVATE -fsanitize=address,undefined)
endif()