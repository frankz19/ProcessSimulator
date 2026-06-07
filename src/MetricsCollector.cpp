#include "MetricsCollector.h"
#include <iostream>
#include <iomanip>

MetricsCollector::MetricsCollector() : totalTicks(0), idleTicks(0), completedProcesses(0) {}

void MetricsCollector::recordProcessArrival(const Process& process) {
    metrics[process.id] = { process.id, process.arrivalTime, process.burstTime, 0, 0, 0, 0, 0 };
}

void MetricsCollector::recordBlockedTick(int processId) {
    metrics[processId].blockedTicks++;
}

void MetricsCollector::recordTick(int currentTime, Process* runningProcess) {
    totalTicks++;
    if (runningProcess == nullptr) {
        idleTicks++;
    } else {
        int id = runningProcess->id;
        metrics[id].executionTicks++;
        
        if (metrics[id].executionTicks == metrics[id].burstTime) {
            metrics[id].completionTime = currentTime;
            metrics[id].turnaroundTime = metrics[id].completionTime - metrics[id].arrivalTime;
            // Fórmula real de OS: Espera = Total - Ráfaga CPU - Ráfaga I/O
            metrics[id].waitingTime = metrics[id].turnaroundTime - metrics[id].burstTime - metrics[id].blockedTicks;
            completedProcesses++;
        }
    }
}

float MetricsCollector::getCpuUtilization() const {
    if (totalTicks == 0) return 0.0f;
    return ((totalTicks - idleTicks) / static_cast<float>(totalTicks)) * 100.0f;
}

float MetricsCollector::getAverageWaitingTime() const {
    if (completedProcesses == 0) return 0.0f;
    int totalWait = 0;
    for (const auto& pair : metrics) {
        if (pair.second.executionTicks == pair.second.burstTime) totalWait += pair.second.waitingTime;
    }
    return totalWait / static_cast<float>(completedProcesses);
}

float MetricsCollector::getAverageTurnaroundTime() const {
    if (completedProcesses == 0) return 0.0f;
    int totalTurnaround = 0;
    for (const auto& pair : metrics) {
        if (pair.second.executionTicks == pair.second.burstTime) totalTurnaround += pair.second.turnaroundTime;
    }
    return totalTurnaround / static_cast<float>(completedProcesses);
}

float MetricsCollector::getAverageExecutionTime() const {
    if (completedProcesses == 0) return 0.0f;
    int totalExec = 0;
    for (const auto& pair : metrics) {
        if (pair.second.executionTicks == pair.second.burstTime) totalExec += pair.second.burstTime;
    }
    return totalExec / static_cast<float>(completedProcesses);
}

float MetricsCollector::getAverageBlockTime() const {
    if (completedProcesses == 0) return 0.0f;
    int totalBlocked = 0;
    for (const auto& pair : metrics) {
        if (pair.second.executionTicks == pair.second.burstTime) totalBlocked += pair.second.blockedTicks;
    }
    return totalBlocked / static_cast<float>(completedProcesses);
}

float MetricsCollector::getArrivalRate() const {
    if (totalTicks == 0) return 0.0f;
    return metrics.size() / static_cast<float>(totalTicks);
}

int MetricsCollector::getTotalCompletedProcesses() const {
    return completedProcesses;
}

int MetricsCollector::getTotalTime() const {
    return totalTicks;
}

void MetricsCollector::printReport() const {}