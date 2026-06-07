#include "SRTFScheduler.h"
#include <algorithm>

SRTFScheduler::SRTFScheduler() : currentProcess(nullptr) {}

void SRTFScheduler::addProcess(const Process& process) {
    processes.push_back(std::make_unique<Process>(process));
    readyQueue.push_back(processes.back().get());
}

Process* SRTFScheduler::tick() {
    if (currentProcess != nullptr) {
        currentProcess->remainingTime--;
        if (currentProcess->remainingTime <= 0) {
            currentProcess->state = ProcessState::TERMINATED;
            currentProcess = nullptr;
        }
    }

    if (currentProcess != nullptr && !readyQueue.empty()) {
        auto shortest = std::min_element(readyQueue.begin(), readyQueue.end(),
            [](Process* a, Process* b) {
                return a->remainingTime < b->remainingTime;
            });
            
        if ((*shortest)->remainingTime < currentProcess->remainingTime) {
            currentProcess->state = ProcessState::READY;
            readyQueue.push_back(currentProcess);
            currentProcess = *shortest;
            currentProcess->state = ProcessState::RUNNING;
            readyQueue.erase(shortest);
        }
    }

    if (currentProcess == nullptr && !readyQueue.empty()) {
        auto shortest = std::min_element(readyQueue.begin(), readyQueue.end(),
            [](Process* a, Process* b) {
                return a->remainingTime < b->remainingTime;
            });
        currentProcess = *shortest;
        currentProcess->state = ProcessState::RUNNING;
        readyQueue.erase(shortest);
    }

    return currentProcess;
}

bool SRTFScheduler::isFinished() const {
    return currentProcess == nullptr && readyQueue.empty();
}

const std::vector<std::unique_ptr<Process>>& SRTFScheduler::getProcesses() const {
    return processes;
}
