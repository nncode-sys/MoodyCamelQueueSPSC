#pragma once

#include <iostream>
#include <vector>
#include <mutex>
#include <utility>
#include <stdexcept>
#include <string>

template <typename T>
class MemoryPool
{
private:
    union ChunkElement
    {
        alignas(T) char data[sizeof(T)];
        ChunkElement *next;
    };

    size_t m_currentCapacity;
    double m_growthPercentage;
    ChunkElement *m_freeListHead;

    std::vector<ChunkElement *> m_memoryChunks;
    std::mutex m_mutex;

    void expandPool(size_t numBlocks)
    {
        if (numBlocks == 0)
            return;

        ChunkElement *newChunk = new ChunkElement[numBlocks];
        m_memoryChunks.push_back(newChunk);

        for (size_t i = 0; i < numBlocks; ++i)
        {
            newChunk[i].next = m_freeListHead;
            m_freeListHead = &newChunk[i];
        }

        m_currentCapacity += numBlocks;
        std::cout << "[MemPool<T>] Expanded by " << numBlocks
                  << " blocks. New capacity: " << m_currentCapacity << "\n";
    }

public:
    explicit MemoryPool(size_t initialCapacity, double growthPercentage = 50.0)
        : m_currentCapacity(0), m_growthPercentage(growthPercentage), m_freeListHead(nullptr)
    {

        if (growthPercentage <= 0)
            throw std::invalid_argument("Growth percentage must be > 0");
        expandPool(initialCapacity);
    }

    ~MemoryPool()
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        for (ChunkElement *chunk : m_memoryChunks)
        {
            delete[] chunk;
        }
    }

    MemoryPool(const MemoryPool &) = delete;
    MemoryPool &operator=(const MemoryPool &) = delete;
    MemoryPool(MemoryPool &&) = delete;
    MemoryPool &operator=(MemoryPool &&) = delete;

    template <typename... Args>
    T *create(Args &&...args)
    {
        std::lock_guard<std::mutex> lock(m_mutex);

        if (m_freeListHead == nullptr)
        {
            size_t blocksToAdd = static_cast<size_t>(m_currentCapacity * (m_growthPercentage / 100.0));
            if (blocksToAdd == 0)
                blocksToAdd = 1;
            expandPool(blocksToAdd);
        }

        ChunkElement *block = m_freeListHead;
        m_freeListHead = m_freeListHead->next;

        return new (block->data) T(std::forward<Args>(args)...);
    }

    void destroy(T *ptr)
    {
        if (ptr == nullptr)
            return;

        ptr->~T();

        std::lock_guard<std::mutex> lock(m_mutex);

        ChunkElement *block = reinterpret_cast<ChunkElement *>(ptr);
        block->next = m_freeListHead;
        m_freeListHead = block;
    }

    size_t getCapacity() const { return m_currentCapacity; }
};