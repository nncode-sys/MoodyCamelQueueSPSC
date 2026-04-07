cmake_minimum_required(VERSION 3.14)
project(ReaderWriterQueueDemo CXX)

# Use C++11 or higher
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find the standard threading library for your OS
find_package(Threads REQUIRED)

# Create the executable
add_executable(demo src/main.cpp)

# Link threads
target_link_libraries(demo PRIVATE Threads::Threads)

# Tell CMake where to find your local header files
target_include_directories(demo PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)