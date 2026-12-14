#include "cpu_scheduling.h"

#include <algorithm>
#include <numeric>
#include <stdexcept>

namespace novaos {
namespace {
struct Job {
    Process p;
    int inputIndex = 0;
    int remaining = 0;
    int completion = 0;
};

void appendSegment(std::vector<GanttSegment>& chart, const std::string& id,
                   int start, int end) {
    if (end <= start) return;
    if (!chart.empty() && chart.back().processId == id &&
        chart.back().endTime == start) {
        chart.back().endTime = end;
    } else {
        chart.push_back({id, start, end});
    }
}

void validate(const std::vector<Process>& ps, CpuAlgorithm algorithm, int quantum) {
    for (std::size_t i = 0; i < ps.size(); ++i) {
        if (ps[i].id.empty()) throw std::invalid_argument("Process ID cannot be empty.");
        if (ps[i].arrivalTime < 0) throw std::invalid_argument("Arrival time cannot be negative.");
        if (ps[i].burstTime <= 0) throw std::invalid_argument("Burst time must be positive.");
        for (std::size_t j = 0; j < i; ++j)
            if (ps[i].id == ps[j].id) throw std::invalid_argument("Process IDs must be unique.");
    }
    if (algorithm == CpuAlgorithm::RoundRobin && quantum <= 0)
        throw std::invalid_argument("Round Robin time quantum must be positive.");
}

CpuScheduleResult buildResult(const std::vector<Job>& jobs,
                              const std::vector<GanttSegment>& chart) {
    CpuScheduleResult out;
    out.gantt = chart;
    double sumWT = 0.0, sumTAT = 0.0;
    out.processes.resize(jobs.size());

    for (const Job& j : jobs) {
        ProcessMetrics m;
        m.id = j.p.id;
        m.arrivalTime = j.p.arrivalTime;
        m.burstTime = j.p.burstTime;
        m.priority = j.p.priority;
        m.completionTime = j.completion;
        m.turnaroundTime = m.completionTime - m.arrivalTime;
        m.waitingTime = m.turnaroundTime - m.burstTime;
        out.processes[static_cast<std::size_t>(j.inputIndex)] = m;
        sumWT += m.waitingTime;
        sumTAT += m.turnaroundTime;
    }
    if (!jobs.empty()) {
        out.averageWaitingTime = sumWT / jobs.size();
        out.averageTurnaroundTime = sumTAT / jobs.size();
    }
    return out;
}
} // namespace

CpuScheduleResult CpuScheduling::run(const std::vector<Process>& processes,
                                     CpuAlgorithm algorithm, int timeQuantum) {
    validate(processes, algorithm, timeQuantum);
    std::vector<Job> jobs;
    jobs.reserve(processes.size());
    for (int i = 0; i < static_cast<int>(processes.size()); ++i)
        jobs.push_back({processes[static_cast<std::size_t>(i)], i,
                        processes[static_cast<std::size_t>(i)].burstTime, 0});

    std::vector<GanttSegment> chart;
    const int n = static_cast<int>(jobs.size());
    if (n == 0) return {};

    if (algorithm == CpuAlgorithm::FCFS || algorithm == CpuAlgorithm::SJF ||
        algorithm == CpuAlgorithm::Priority) {
        std::vector<int> pending(n);
        std::iota(pending.begin(), pending.end(), 0);
        int time = 0;

        while (!pending.empty()) {
            std::vector<int> ready;
            for (int i : pending)
                if (jobs[i].p.arrivalTime <= time) ready.push_back(i);

            if (ready.empty()) {
                int nextArrival = jobs[pending.front()].p.arrivalTime;
                for (int i : pending) nextArrival = std::min(nextArrival, jobs[i].p.arrivalTime);
                appendSegment(chart, "IDLE", time, nextArrival);
                time = nextArrival;
                continue;
            }

            int chosen = ready.front();
            for (int i : ready) {
                const Job& a = jobs[i];
                const Job& b = jobs[chosen];
                bool better = false;
                if (algorithm == CpuAlgorithm::FCFS) {
                    better = a.p.arrivalTime < b.p.arrivalTime ||
                        (a.p.arrivalTime == b.p.arrivalTime && a.inputIndex < b.inputIndex);
                } else if (algorithm == CpuAlgorithm::SJF) {
                    better = a.p.burstTime < b.p.burstTime ||
                        (a.p.burstTime == b.p.burstTime && a.inputIndex < b.inputIndex);
                } else {
                    better = a.p.priority < b.p.priority ||
                        (a.p.priority == b.p.priority && a.inputIndex < b.inputIndex);
                }
                if (better) chosen = i;
            }

            int start = time;
            time += jobs[chosen].p.burstTime;
            jobs[chosen].completion = time;
            appendSegment(chart, jobs[chosen].p.id, start, time);
            pending.erase(std::remove(pending.begin(), pending.end(), chosen), pending.end());
        }
    } else if (algorithm == CpuAlgorithm::SRTF) {
        int time = 0, completed = 0;
        while (completed < n) {
            int chosen = -1;
            for (int i = 0; i < n; ++i) {
                if (jobs[i].remaining <= 0 || jobs[i].p.arrivalTime > time) continue;
                if (chosen == -1 || jobs[i].remaining < jobs[chosen].remaining ||
                    (jobs[i].remaining == jobs[chosen].remaining &&
                     jobs[i].inputIndex < jobs[chosen].inputIndex))
                    chosen = i;
            }
            if (chosen == -1) {
                int nextArrival = -1;
                for (const Job& j : jobs)
                    if (j.remaining > 0 &&
                        (nextArrival == -1 || j.p.arrivalTime < nextArrival))
                        nextArrival = j.p.arrivalTime;
                appendSegment(chart, "IDLE", time, nextArrival);
                time = nextArrival;
                continue;
            }
            appendSegment(chart, jobs[chosen].p.id, time, time + 1);
            --jobs[chosen].remaining;
            ++time;
            if (jobs[chosen].remaining == 0) {
                jobs[chosen].completion = time;
                ++completed;
            }
        }
    } else { // Round Robin
        std::vector<int> order(n);
        std::iota(order.begin(), order.end(), 0);
        std::stable_sort(order.begin(), order.end(), [&jobs](int a, int b) {
            return jobs[a].p.arrivalTime < jobs[b].p.arrivalTime;
        });

        std::vector<int> ready;
        std::size_t next = 0;
        int time = 0, completed = 0;
        while (completed < n) {
            while (next < order.size() && jobs[order[next]].p.arrivalTime <= time)
                ready.push_back(order[next++]);

            if (ready.empty()) {
                int nextTime = jobs[order[next]].p.arrivalTime;
                appendSegment(chart, "IDLE", time, nextTime);
                time = nextTime;
                continue;
            }

            int current = ready.front();
            ready.erase(ready.begin());
            int slice = std::min(timeQuantum, jobs[current].remaining);
            int end = time + slice;

            while (next < order.size() && jobs[order[next]].p.arrivalTime < end)
                ready.push_back(order[next++]);

            appendSegment(chart, jobs[current].p.id, time, end);
            time = end;
            jobs[current].remaining -= slice;

            while (next < order.size() && jobs[order[next]].p.arrivalTime <= time)
                ready.push_back(order[next++]);

            if (jobs[current].remaining > 0) ready.push_back(current);
            else {
                jobs[current].completion = time;
                ++completed;
            }
        }
    }
    return buildResult(jobs, chart);
}
} // namespace novaos
