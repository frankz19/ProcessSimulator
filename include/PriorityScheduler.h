#pragma once

#include "Scheduler.h"
#include <vector>
#include <memory>

class PriorityScheduler : public Scheduler {
private:
    std::vector<std::unique_ptr<Process>> processes;
    std::vector<Process*> readyQueue;
    Process* currentProcess;

public:
    PriorityScheduler();
    void addProcess(const Process& process) override;
    Process* tick() override;
    bool isFinished() const override;
    const std::vector<std::unique_ptr<Process>>& getProcesses() const override;
};
