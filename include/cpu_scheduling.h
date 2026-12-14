#ifndef NOVAOS_CPU_SCHEDULING_H
#define NOVAOS_CPU_SCHEDULING_H

#include <string>
#include <vector>

namespace novaos {

enum class CpuAlgorithm { FCFS, SJF, SRTF, Priority, RoundRobin };

struct Process {
    std::string id;
    int arrivalTime = 0;
    int burstTime = 1;
    int priority = 1; // Lower value means higher priority.
};

struct GanttSegment {
    std::string processId; // "IDLE" means the CPU is idle.
    int startTime = 0;
    int endTime = 0;
};

struct ProcessMetrics {
    std::string id;
    int arrivalTime = 0;
    int burstTime = 0;
    int priority = 1;
    int completionTime = 0;
    int turnaroundTime = 0;
    int waitingTime = 0;
};

struct CpuScheduleResult {
    std::vector<ProcessMetrics> processes; // Same order as input.
    std::vector<GanttSegment> gantt;
    double averageWaitingTime = 0.0;
    double averageTurnaroundTime = 0.0;
};

class CpuScheduling {
public:
    // SJF and Priority are non-preemptive. SRTF is preemptive.
    // Round Robin requires a positive time quantum.
    static CpuScheduleResult run(const std::vector<Process>& processes,
                                 CpuAlgorithm algorithm,
                                 int timeQuantum = 1);
};

} // namespace novaos
#endif
