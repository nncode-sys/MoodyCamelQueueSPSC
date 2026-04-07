#include <iostream>
#include <thread>
#include <chrono>
#include <atomic>

// Local includes
#include "readerwriterqueue.h"
#include "MemoryPool.h"
#include "Poolode.h"

int main()
{
    // Initialize your MemoryPool with a starting capacity of 100
    MemoryPool<POOLODE> myPool(100);

    // Initialize the queue to transport our custom smart pointers
    moodycamel::ReaderWriterQueue<PoolPtr> queue(100);

    std::atomic<bool> producer_done{false};

    // --- PRODUCER THREAD ---
    std::thread producer([&]()
                         {
        for (int i = 1; i <= 20; ++i) {
            
            // Allocate the object using your pool
            POOLODE* raw_ptr = myPool.create(i);
            
            // Wrap it in the smart pointer with our custom deleter
            PoolPtr node(raw_ptr, PoolDeleter{&myPool});
            
            std::cout << "[Producer] Sent POOLODE ID: " << node->id << "\n";
            
            // Move it into the queue (transfers ownership to the consumer)
            queue.enqueue(std::move(node));
            
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
        
        producer_done = true;
        std::cout << "[Producer] Finished generating data.\n"; });

    // --- CONSUMER THREAD ---
    std::thread consumer([&]()
                         {
        // Empty pointer ready to receive data
        PoolPtr node(nullptr, PoolDeleter{nullptr});
        
        while (!producer_done || queue.peek() != nullptr) {
            
            if (queue.try_dequeue(node)) {
                
                std::cout << "  [Consumer] Processed POOLODE ID: " << node->id << "\n";
                
                // Memory is safely returned to myPool when 'node' resets on the next loop
                
            } else {
                std::this_thread::yield();
            }
        }
        std::cout << "  [Consumer] Finished processing data.\n"; });

    // Wait for completion
    producer.join();
    consumer.join();

    std::cout << "Main program exiting smoothly. Pool destructs cleanly.\n";
    return 0;
}