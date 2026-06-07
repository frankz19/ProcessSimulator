#pragma once

#include "Scheduler.h"
#include <vector>
#include <list>
#include <memory>

class PreemptivePriorityScheduler : public Scheduler {
private:
    std::vector<std::unique_ptr<Process>> processes;
    std::list<Process*> readyQueue;
    Process* currentProcess;

public:
    PreemptivePriorityScheduler();
    void addProcess(const Process& process) override;
    Process* tick() override;
    bool isFinished() const override;
    const std::vector<std::unique_ptr<Process>>& getProcesses() const override;
};
