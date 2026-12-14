#ifndef NOVAOS_SYNCHRONIZATION_H
#define NOVAOS_SYNCHRONIZATION_H
#include <string>
#include <vector>

namespace novaos {
enum class SyncEventType { Produce, Consume, Wait, Signal, Blocked };
struct SyncEvent {
    SyncEventType type;
    std::string actor;
    int value = 0;
    std::string message;
};
struct ProducerConsumerResult {
    std::vector<int> finalBuffer;
    std::vector<SyncEvent> log;
};
// Deterministic educational simulation: producers run first, then consumers.
// It illustrates bounded-buffer capacity and item flow, not OS thread scheduling.
class Synchronization {
public:
    static ProducerConsumerResult producerConsumer(const std::vector<int>& items,
        int bufferCapacity, int consumeCount = -1);
    // Educational counting-semaphore trace. Initial count must be >= 0.
    static std::vector<SyncEvent> semaphoreSimulation(int initialCount,
        const std::vector<std::string>& operations);
};
}
#endif
