#include "bankers_algorithm.h"
#include <stdexcept>

namespace novaos {
BankerResult BankersAlgorithm::checkSafety(
    const std::vector<std::vector<int>>& allocation,
    const std::vector<std::vector<int>>& maximum,
    const std::vector<int>& available) {
    const std::size_t n = allocation.size();
    const std::size_t m = available.size();
    if (maximum.size() != n) throw std::invalid_argument("Allocation and maximum must have same process count.");
    for (std::size_t i = 0; i < n; ++i) {
        if (allocation[i].size() != m || maximum[i].size() != m)
            throw std::invalid_argument("Every process row must match resource count.");
        for (std::size_t j = 0; j < m; ++j) {
            if (allocation[i][j] < 0 || maximum[i][j] < 0 || available[j] < 0)
                throw std::invalid_argument("Resource values cannot be negative.");
            if (allocation[i][j] > maximum[i][j])
                throw std::invalid_argument("Allocation cannot exceed maximum demand.");
        }
    }

    BankerResult result;
    result.need.assign(n, std::vector<int>(m, 0));
    for (std::size_t i = 0; i < n; ++i)
        for (std::size_t j = 0; j < m; ++j)
            result.need[i][j] = maximum[i][j] - allocation[i][j];

    std::vector<int> work = available;
    std::vector<bool> finish(n, false);
    bool progress = true;
    while (result.safeSequence.size() < n && progress) {
        progress = false;
        for (std::size_t i = 0; i < n; ++i) {
            if (finish[i]) continue;
            bool canFinish = true;
            for (std::size_t j = 0; j < m; ++j)
                if (result.need[i][j] > work[j]) { canFinish = false; break; }

            if (canFinish) {
                for (std::size_t j = 0; j < m; ++j) work[j] += allocation[i][j];
                finish[i] = true;
                result.safeSequence.push_back(static_cast<int>(i));
                progress = true;
            }
        }
    }

    result.safe = result.safeSequence.size() == n;
    result.message = result.safe ? "System is in a SAFE state."
                                 : "System is in an UNSAFE state; no complete safe sequence exists.";
    return result;
}
}
