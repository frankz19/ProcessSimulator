#include "PriorityScheduler.h"
#include <algorithm>

PriorityScheduler::PriorityScheduler() : currentProcess(nullptr) {}

void PriorityScheduler::addProcess(const Process& process) {
    processes.push_back(std::make_unique<Process>(process));
    readyQueue.push_back(processes.back().get());
}

Process* PriorityScheduler::tick() {
    if (currentProcess != nullptr) {
        currentProcess->remainingTime--;
        if (currentProcess->remainingTime <= 0) {
            currentProcess->state = ProcessState::TERMINATED;
            currentProcess = nullptr;
        }
    }

    if (currentProcess == nullptr && !readyQueue.empty()) {
        auto highestPriority = std::min_element(readyQueue.begin(), readyQueue.end(),
            [](Process* a, Process* b) {
                return a->priority < b->priority;
            });
        
        currentProcess = *highestPriority;
        currentProcess->state = ProcessState::RUNNING;
        readyQueue.erase(highestPriority);
    }

    return currentProcess;
}

bool PriorityScheduler::isFinished() const {
    return currentProcess == nullptr && readyQueue.empty();
}

const std::vector<std::unique_ptr<Process>>& PriorityScheduler::getProcesses() const {
    return processes;
}
