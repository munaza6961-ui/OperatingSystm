#ifndef NOVAOS_MEMORY_MANAGEMENT_H
#define NOVAOS_MEMORY_MANAGEMENT_H
#include <vector>
#include <string>

namespace novaos {
enum class AllocationStrategy { FirstFit, BestFit, WorstFit };
struct MemoryBlock {
    int id = 0;
    int totalSize = 0;
    int remainingSize = 0;
};
struct MemoryAllocation {
    int processId = 0;
    int processSize = 0;
    int blockId = -1; // -1 means not allocated.
    bool allocated = false;
};
struct MemoryAllocationResult {
    std::vector<MemoryBlock> blocks;
    std::vector<MemoryAllocation> allocations;
    int allocatedCount = 0;
    int unallocatedCount = 0;
};
class MemoryManagement {
public:
    static MemoryAllocationResult allocate(const std::vector<int>& blockSizes,
        const std::vector<int>& processSizes, AllocationStrategy strategy);
};
}
#endif
