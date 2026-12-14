#include "memory_management.h"
#include <algorithm>
#include <stdexcept>

namespace novaos {
MemoryAllocationResult MemoryManagement::allocate(const std::vector<int>& blockSizes,
    const std::vector<int>& processSizes, AllocationStrategy strategy) {
    MemoryAllocationResult result;
    for (std::size_t i = 0; i < blockSizes.size(); ++i) {
        if (blockSizes[i] < 0) throw std::invalid_argument("Block sizes cannot be negative.");
        result.blocks.push_back({static_cast<int>(i + 1), blockSizes[i], blockSizes[i]});
    }
    for (std::size_t i = 0; i < processSizes.size(); ++i) {
        int size = processSizes[i];
        if (size <= 0) throw std::invalid_argument("Process sizes must be positive.");

        int chosen = -1;
        for (int b = 0; b < static_cast<int>(result.blocks.size()); ++b) {
            const auto& block = result.blocks[static_cast<std::size_t>(b)];
            if (block.remainingSize < size) continue;
            if (strategy == AllocationStrategy::FirstFit) { chosen = b; break; }
            if (chosen == -1 ||
                (strategy == AllocationStrategy::BestFit &&
                 block.remainingSize < result.blocks[static_cast<std::size_t>(chosen)].remainingSize) ||
                (strategy == AllocationStrategy::WorstFit &&
                 block.remainingSize > result.blocks[static_cast<std::size_t>(chosen)].remainingSize))
                chosen = b;
        }

        MemoryAllocation row;
        row.processId = static_cast<int>(i + 1);
        row.processSize = size;
        if (chosen >= 0) {
            row.allocated = true;
            row.blockId = result.blocks[static_cast<std::size_t>(chosen)].id;
            result.blocks[static_cast<std::size_t>(chosen)].remainingSize -= size;
            ++result.allocatedCount;
        } else {
            ++result.unallocatedCount;
        }
        result.allocations.push_back(row);
    }
    return result;
}
}
