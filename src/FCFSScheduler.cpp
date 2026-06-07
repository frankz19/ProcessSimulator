#include "FCFSScheduler.h"

FCFSScheduler::FCFSScheduler() : currentProcess(nullptr) {}

void FCFSScheduler::addProcess(const Process& process) {
    processes.push_back(std::make_unique<Process>(process));
    readyQueue.push_back(processes.back().get());
}

Process* FCFSScheduler::tick() {
    if (currentProcess != nullptr) {
        currentProcess->remainingTime--;
        if (currentProcess->remainingTime <= 0) {
            currentProcess->state = ProcessState::TERMINATED;
            currentProcess = nullptr;
        }
    }

    if (currentProcess == nullptr && !readyQueue.empty()) {
        currentProcess = readyQueue.front();
        currentProcess->state = ProcessState::RUNNING;
        readyQueue.pop_front();
    }

    return currentProcess;
}

bool FCFSScheduler::isFinished() const {
    return currentProcess == nullptr && readyQueue.empty();
}

const std::vector<std::unique_ptr<Process>>& FCFSScheduler::getProcesses() const {
    return processes;
}
