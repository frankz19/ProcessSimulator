#pragma once

#include "Process.h"
#include <vector>
#include <memory>

class Scheduler {
public:
    virtual ~Scheduler() = default;
    virtual void addProcess(const Process& process) = 0;
    virtual Process* tick() = 0;
    virtual bool isFinished() const = 0;
    virtual const std::vector<std::unique_ptr<Process>>& getProcesses() const = 0;
};
