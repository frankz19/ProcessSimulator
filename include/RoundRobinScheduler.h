#pragma once

#include "Scheduler.h"
#include <list>
#include <vector>
#include <memory>

class RoundRobinScheduler : public Scheduler {
private:
    std::vector<std::unique_ptr<Process>> processes;
    std::list<Process*> readyQueue;
    Process* currentProcess;
    int quantum;
    int currentQuantumTicks;

public:
    explicit RoundRobinScheduler(int timeQuantum);
    void addProcess(const Process& process) override;
    Process* tick() override;
    bool isFinished() const override;
    const std::vector<std::unique_ptr<Process>>& getProcesses() const override;
};
