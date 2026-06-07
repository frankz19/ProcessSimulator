#include "PreemptivePriorityScheduler.h"
#include <algorithm>

PreemptivePriorityScheduler::PreemptivePriorityScheduler() : currentProcess(nullptr) {}

void PreemptivePriorityScheduler::addProcess(const Process& process) {
    processes.push_back(std::make_unique<Process>(process));
    readyQueue.push_back(processes.back().get());
}

Process* PreemptivePriorityScheduler::tick() {
    if (currentProcess != nullptr) {
        currentProcess->remainingTime--;
        if (currentProcess->remainingTime <= 0) {
            currentProcess->state = ProcessState::TERMINATED;
            currentProcess = nullptr;
        }
    }

    if (currentProcess != nullptr && !readyQueue.empty()) {
        auto highestPriority = std::min_element(readyQueue.begin(), readyQueue.end(),
            [](Process* a, Process* b) {
                return a->priority < b->priority;
            });
            
        if ((*highestPriority)->priority < currentProcess->priority) {
            currentProcess->state = ProcessState::READY;
            readyQueue.push_back(currentProcess);
            currentProcess = *highestPriority;
            currentProcess->state = ProcessState::RUNNING;
            readyQueue.erase(highestPriority);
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

bool PreemptivePriorityScheduler::isFinished() const {
    return currentProcess == nullptr && readyQueue.empty();
}

const std::vector<std::unique_ptr<Process>>& PreemptivePriorityScheduler::getProcesses() const {
    return processes;
}
