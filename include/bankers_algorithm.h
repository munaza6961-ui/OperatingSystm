#ifndef NOVAOS_BANKERS_ALGORITHM_H
#define NOVAOS_BANKERS_ALGORITHM_H
#include <vector>
#include <string>

namespace novaos {
struct BankerResult {
    bool safe = false;
    std::vector<int> safeSequence;
    std::vector<std::vector<int>> need;
    std::string message;
};
class BankersAlgorithm {
public:
    // allocation and maximum are [process][resource].
    // available is [resource].
    static BankerResult checkSafety(const std::vector<std::vector<int>>& allocation,
        const std::vector<std::vector<int>>& maximum,
        const std::vector<int>& available);
};
}
#endif
