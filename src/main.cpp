#include <iostream>
#include <thread>
#include <chrono>
#include <atomic>

// This includes the local header from your 'include' folder
#include "readerwriterqueue.h"

int main()
{
    // Initialize the SPSC Queue.
    // We pre-allocate space for 100 items to avoid dynamic allocation during execution.
    moodycamel::ReaderWriterQueue<int> queue(100);

    // We use an atomic boolean to signal the consumer when the producer is finished.
    std::atomic<bool> producer_done{false};

    // --- PRODUCER THREAD ---
    std::thread producer([&]()
                         {
        for (int i = 1; i <= 20; ++i) {
            // enqueue() returns false only if memory allocation fails 
            queue.enqueue(i);
            std::cout << "[Producer] Enqueued item: " << i << "\n";
            
            // Simulate some work being done to generate data
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
        
        // Signal that no more items will be sent
        producer_done = true;
        std::cout << "[Producer] Finished generating data.\n"; });

    // --- CONSUMER THREAD ---
    std::thread consumer([&]()
                         {
        int item;
        
        // Keep looping as long as the producer is active OR the queue still has items.
        // queue.peek() checks if there is anything left to dequeue.
        while (!producer_done || queue.peek() != nullptr) {
            
            // try_dequeue is lock-free and non-blocking. 
            // It returns true if it successfully grabbed an item.
            if (queue.try_dequeue(item)) {
                std::cout << "  [Consumer] Processed item: " << item << "\n";
            } else {
                // If the queue is empty, sleep briefly to prevent busy-waiting
                std::this_thread::sleep_for(std::chrono::milliseconds(5));
            }
        }
        std::cout << "  [Consumer] Finished processing data.\n"; });

    // Wait for both threads to complete
    producer.join();
    consumer.join();

    std::cout << "Main program exiting gracefully.\n";
    return 0;
}