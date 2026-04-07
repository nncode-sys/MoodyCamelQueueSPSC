# ReaderWriterQueue C++ Demo

This repository provides a self-contained, high-performance C++ demonstration of a Single-Producer, Single-Consumer (SPSC) lock-free queue using [Cameron314's `ReaderWriterQueue`](https://github.com/cameron314/readerwriterqueue). 

It is designed to be a starting point for low-latency data processing, demonstrating safe, asynchronous data passing between threads without the overhead of traditional mutex locks.

## Project Structure

The project uses locally vendored header files to ensure offline compilation and exact version control.

```text
readerwriterqueue_demo/
├── CMakeLists.txt              # CMake build configuration
├── include/
│   ├── atomicops.h             # Required dependency for atomic operations
│   └── readerwriterqueue.h     # The lock-free queue header
├── src/
│   └── main.cpp                # Producer/Consumer threading example
└── .gitignore                  # Git ignore rules for build artifacts