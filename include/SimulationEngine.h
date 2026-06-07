#pragma once

#include "Scheduler.h"
#include "Process.h"
#include "MetricsCollector.h"
#include <memory>
#include <vector>

class SimulationEngine {
private:
    std::unique_ptr<Scheduler> scheduler;
    MetricsCollector metrics;
    int currentTime;

public:
    explicit SimulationEngine(std::unique_ptr<Scheduler> schedulerStrategy);
    
    void addProcess(const Process& process);
    Process* tick();
    void run();
    bool isSimulationComplete() const;
    int getCurrentTime() const;
    const MetricsCollector& getMetrics() const;
    const std::vector<std::unique_ptr<Process>>& getProcesses() const;
};
