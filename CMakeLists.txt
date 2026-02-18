# CMakeLists.txt for bloody-silent
cmake_minimum_required(VERSION 3.10)
project(bloody-silent)

# Enable testing
enable_testing()

# Set C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find libusb-1.0 package
find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBUSB REQUIRED libusb-1.0)

# Include directories
include_directories(${LIBUSB_INCLUDE_DIRS})

# Source files
set(SOURCES
    main.cpp
    SimpleMouse.cpp
    LibUsbDriver.cpp
)

# Create executable
add_executable(bloody-silent ${SOURCES})

# Link libraries
target_link_libraries(bloody-silent ${LIBUSB_LIBRARIES})

# Set compile flags
target_compile_options(bloody-silent PRIVATE ${LIBUSB_CFLAGS_OTHER})

# Add tests subdirectory
add_subdirectory(tests)