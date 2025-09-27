cmake_minimum_required(VERSION 3.16)
project(EventServer VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Put compiled binaries in bin/
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Add include directory
include_directories(include)

# Gather sources
file(GLOB SRC_FILES src/*.cpp)

# Define executable
add_executable(event_server ${SRC_FILES})
