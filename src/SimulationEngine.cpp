#include "SimulationEngine.h"

SimulationEngine::SimulationEngine(std::unique_ptr<Scheduler> schedulerStrategy)
    : scheduler(std::move(schedulerStrategy)), currentTime(0) {}

void SimulationEngine::addProcess(const Process& process) {
    scheduler->addProcess(process);
    metrics.recordProcessArrival(process);
}

Process* SimulationEngine::tick() {
    Process* current = scheduler->tick();
    currentTime++;
    metrics.recordTick(currentTime, current);
    
    // Rastreamos quién está bloqueado en este tick exacto
    for (const auto& p : scheduler->getProcesses()) {
        if (p->state == ProcessState::BLOCKED) {
            metrics.recordBlockedTick(p->id);
        }
    }
    
    return current;
}

void SimulationEngine::run() {
    while (!isSimulationComplete()) {
        tick();
    }
}

bool SimulationEngine::isSimulationComplete() const {
    return scheduler->isFinished();
}

int SimulationEngine::getCurrentTime() const {
    return currentTime;
}

const MetricsCollector& SimulationEngine::getMetrics() const {
    return metrics;
}

const std::vector<std::unique_ptr<Process>>& SimulationEngine::getProcesses() const {
    return scheduler->getProcesses();
}