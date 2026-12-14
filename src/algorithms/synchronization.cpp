#include "synchronization.h"
#include <stdexcept>

namespace novaos {
ProducerConsumerResult Synchronization::producerConsumer(const std::vector<int>& items,
    int capacity, int consumeCount) {
    if (capacity <= 0) throw std::invalid_argument("Buffer capacity must be positive.");
    if (consumeCount < -1) throw std::invalid_argument("Consume count must be -1 or non-negative.");
    ProducerConsumerResult result;
    const int wanted = consumeCount == -1 ? static_cast<int>(items.size())
                                          : consumeCount;
    int consumed = 0;

    for (int item : items) {
        if (static_cast<int>(result.finalBuffer.size()) == capacity) {
            result.log.push_back({SyncEventType::Blocked, "Producer", item,
                                  "Buffer full: producer waits."});
            // For a deterministic trace, consume one item to make space.
            if (!result.finalBuffer.empty() && consumed < wanted) {
                int value = result.finalBuffer.front();
                result.finalBuffer.erase(result.finalBuffer.begin());
                ++consumed;
                result.log.push_back({SyncEventType::Consume, "Consumer", value,
                                      "Consumer removes an item; buffer has space."});
            } else {
                result.log.push_back({SyncEventType::Blocked, "Producer", item,
                                      "No consumer operation available; item not produced."});
                continue;
            }
        }
        result.finalBuffer.push_back(item);
        result.log.push_back({SyncEventType::Produce, "Producer", item,
                              "Producer adds item to the bounded buffer."});
    }

    while (!result.finalBuffer.empty() && consumed < wanted) {
        int value = result.finalBuffer.front();
        result.finalBuffer.erase(result.finalBuffer.begin());
        ++consumed;
        result.log.push_back({SyncEventType::Consume, "Consumer", value,
                              "Consumer removes an item from the buffer."});
    }
    return result;
}

std::vector<SyncEvent> Synchronization::semaphoreSimulation(int count,
    const std::vector<std::string>& operations) {
    if (count < 0) throw std::invalid_argument("Semaphore initial count cannot be negative.");
    std::vector<SyncEvent> log;
    for (const std::string& op : operations) {
        if (op == "wait" || op == "WAIT") {
            if (count > 0) {
                --count;
                log.push_back({SyncEventType::Wait, "Process", count,
                               "wait(): semaphore decremented."});
            } else {
                log.push_back({SyncEventType::Blocked, "Process", count,
                               "wait(): process would block because count is zero."});
            }
        } else if (op == "signal" || op == "SIGNAL") {
            ++count;
            log.push_back({SyncEventType::Signal, "Process", count,
                           "signal(): semaphore incremented."});
        } else {
            throw std::invalid_argument("Semaphore operations must be 'wait' or 'signal'.");
        }
    }
    return log;
}
}
