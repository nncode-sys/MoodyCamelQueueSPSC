#pragma once

#include <memory>
#include "MemoryPool.h"

// Define your custom datatype
struct POOLODE
{
    int id;

    // Constructor allows MemoryPool::create() to forward arguments
    explicit POOLODE(int id_val) : id(id_val) {}
};

// Define the custom deleter for std::unique_ptr
struct PoolDeleter
{
    MemoryPool<POOLODE> *pool;

    void operator()(POOLODE *ptr) const
    {
        if (pool && ptr)
        {
            pool->destroy(ptr);
        }
    }
};

// Define an alias for the smart pointer to keep application code clean
using PoolPtr = std::unique_ptr<POOLODE, PoolDeleter>;