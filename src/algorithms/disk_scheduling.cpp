#include "disk_scheduling.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <stdexcept>

namespace novaos {

DiskScheduleResult DiskScheduling::run(const std::vector<int>& requests,
    int initialHead, int diskSize, DiskAlgorithm algorithm, DiskDirection direction,
    double headLatencyRateMsPerCylinder) {

    if (diskSize <= 0) throw std::invalid_argument("Disk size must be positive.");
    if (initialHead < 0 || initialHead >= diskSize)
        throw std::invalid_argument("Initial head must be within the disk range.");
    if (!std::isfinite(headLatencyRateMsPerCylinder) || headLatencyRateMsPerCylinder <= 0.0)
        throw std::invalid_argument("Head latency rate must be a positive number of milliseconds per cylinder.");
    for (int request : requests)
        if (request < 0 || request >= diskSize)
            throw std::invalid_argument("A request is outside the disk range.");

    std::vector<int> order;
    if (algorithm == DiskAlgorithm::FCFS) {
        order = requests; // Serve requests in the order they arrived.
    } else if (algorithm == DiskAlgorithm::SSTF) {
        // Repeatedly choose the request closest to the current head.
        std::vector<int> pending = requests;
        int head = initialHead;
        while (!pending.empty()) {
            auto best = pending.begin();
            for (auto it = pending.begin(); it != pending.end(); ++it) {
                if (std::abs(*it - head) < std::abs(*best - head))
                    best = it;
            }
            head = *best;
            order.push_back(*best);
            pending.erase(best);
        }
    } else {
        std::vector<int> lower, higher;
        for (int r : requests) {
            if (r < initialHead) lower.push_back(r);
            else higher.push_back(r);
        }
        std::sort(lower.begin(), lower.end());
        std::sort(higher.begin(), higher.end());

        if (algorithm == DiskAlgorithm::SCAN) {
            // The arm travels to the physical end, then reverses.
            if (direction == DiskDirection::Right) {
                order.insert(order.end(), higher.begin(), higher.end());
                order.push_back(diskSize - 1);
                std::reverse(lower.begin(), lower.end());
                order.insert(order.end(), lower.begin(), lower.end());
            } else {
                std::reverse(lower.begin(), lower.end());
                order.insert(order.end(), lower.begin(), lower.end());
                order.push_back(0);
                order.insert(order.end(), higher.begin(), higher.end());
            }
        } else if (algorithm == DiskAlgorithm::CSCAN) {
            // C-SCAN serves in one direction and wraps to the opposite edge.
            if (direction == DiskDirection::Right) {
                order.insert(order.end(), higher.begin(), higher.end());
                order.push_back(diskSize - 1);
                order.push_back(0);
                order.insert(order.end(), lower.begin(), lower.end());
            } else {
                std::reverse(lower.begin(), lower.end());
                order.insert(order.end(), lower.begin(), lower.end());
                order.push_back(0);
                order.push_back(diskSize - 1);
                std::reverse(higher.begin(), higher.end());
                order.insert(order.end(), higher.begin(), higher.end());
            }
        } else if (algorithm == DiskAlgorithm::LOOK) {
            // LOOK reverses at the last request, not at the physical disk edge.
            if (direction == DiskDirection::Right) {
                order.insert(order.end(), higher.begin(), higher.end());
                std::reverse(lower.begin(), lower.end());
                order.insert(order.end(), lower.begin(), lower.end());
            } else {
                std::reverse(lower.begin(), lower.end());
                order.insert(order.end(), lower.begin(), lower.end());
                std::reverse(higher.begin(), higher.end());
                order.insert(order.end(), higher.begin(), higher.end());
            }
        } else { // C-LOOK
            // C-LOOK jumps from the last request in one direction to the
            // first request at the other end, without visiting disk edges.
            if (direction == DiskDirection::Right) {
                order.insert(order.end(), higher.begin(), higher.end());
                order.insert(order.end(), lower.begin(), lower.end());
            } else {
                std::reverse(lower.begin(), lower.end());
                order.insert(order.end(), lower.begin(), lower.end());
                std::reverse(higher.begin(), higher.end());
                order.insert(order.end(), higher.begin(), higher.end());
            }
        }
    }

    DiskScheduleResult result;
    result.sequence.push_back({initialHead, 0});
    int current = initialHead;
    for (int cylinder : order) {
        const int movement = std::abs(cylinder - current);
        result.sequence.push_back({cylinder, movement});
        result.totalHeadMovement += movement;
        current = cylinder;
    }
    if (!requests.empty())
        result.averageMovementPerRequest =
            static_cast<double>(result.totalHeadMovement) / requests.size();
    result.totalSeekTimeMs = result.totalHeadMovement * headLatencyRateMsPerCylinder;
    if (!requests.empty())
        result.averageSeekTimePerRequestMs = result.totalSeekTimeMs / requests.size();
    return result;
}
} // namespace novaos
