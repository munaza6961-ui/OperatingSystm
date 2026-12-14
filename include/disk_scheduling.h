#ifndef NOVAOS_DISK_SCHEDULING_H
#define NOVAOS_DISK_SCHEDULING_H
#include <string>
#include <vector>

namespace novaos {
enum class DiskAlgorithm { FCFS, SSTF, SCAN, CSCAN, LOOK, CLOOK };
enum class DiskDirection { Left, Right };

struct DiskRequestStep {
    int cylinder = 0;
    int movementFromPrevious = 0;
};
struct DiskScheduleResult {
    std::vector<DiskRequestStep> sequence; // Includes initial head position first.
    int totalHeadMovement = 0;
    double averageMovementPerRequest = 0.0;
    double totalSeekTimeMs = 0.0;
    double averageSeekTimePerRequestMs = 0.0;
};
class DiskScheduling {
public:
    // Cylinders are numbered 0..diskSize-1. Direction is used by scan-family algorithms.
    static DiskScheduleResult run(const std::vector<int>& requests,
                                  int initialHead, int diskSize,
                                  DiskAlgorithm algorithm,
                                  DiskDirection direction = DiskDirection::Right,
                                  double headLatencyRateMsPerCylinder = 1.0);
};
}
#endif
