#pragma once

#include "Process.h"
#include <map>
#include <vector>

struct ProcessMetrics {
    int id;
    int arrivalTime;
    int burstTime;
    int executionTicks;
    int completionTime;
    int waitingTime;
    int turnaroundTime;
    int blockedTicks; // NUEVO: Rastreo de I/O
};

class MetricsCollector {
private:
    std::map<int, ProcessMetrics> metrics;
    int totalTicks;
    int idleTicks;
    int completedProcesses;

public:
    MetricsCollector();
    void recordProcessArrival(const Process& process);
    void recordTick(int currentTime, Process* runningProcess);
    void recordBlockedTick(int processId); // NUEVO
    
    float getCpuUtilization() const;
    float getAverageWaitingTime() const;
    float getAverageTurnaroundTime() const;
    float getAverageExecutionTime() const;
    float getAverageBlockTime() const;
    float getArrivalRate() const;
    int getTotalCompletedProcesses() const;
    int getTotalTime() const;
    void printReport() const;
};