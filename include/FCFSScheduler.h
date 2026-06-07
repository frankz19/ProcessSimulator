#pragma once

#include "Scheduler.h"
#include <list>
#include <vector>
#include <memory>

class FCFSScheduler : public Scheduler {
private:
    std::vector<std::unique_ptr<Process>> processes;
    std::list<Process*> readyQueue;
    Process* currentProcess;

public:
    FCFSScheduler();
    void addProcess(const Process& process) override;
    Process* tick() override;
    bool isFinished() const override;
    const std::vector<std::unique_ptr<Process>>& getProcesses() const override;
};
