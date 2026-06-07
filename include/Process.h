#pragma once

enum class ProcessState {
    NEW,
    READY,
    RUNNING,
    BLOCKED,
    TERMINATED
};

struct Process {
    int id;
    int arrivalTime;
    int burstTime;
    int remainingTime;
    int ioBurstTime;
    int priority;
    int waitingTime;
    int turnaroundTime;
    ProcessState state;
};
