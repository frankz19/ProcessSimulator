#include "RandomScheduler.h"
#include <random>

RandomScheduler::RandomScheduler() : currentProcess(nullptr) {}

void RandomScheduler::addProcess(const Process& process) {
    processes.push_back(std::make_unique<Process>(process));
    readyQueue.push_back(processes.back().get());
}

Process* RandomScheduler::tick() {
    if (currentProcess != nullptr) {
        currentProcess->remainingTime--;
        if (currentProcess->remainingTime <= 0) {
            currentProcess->state = ProcessState::TERMINATED;
            currentProcess = nullptr;
        }
    }

    if (currentProcess == nullptr && !readyQueue.empty()) {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> distrib(0, readyQueue.size() - 1);
        
        int selectedIndex = distrib(gen);
        currentProcess = readyQueue[selectedIndex];
        currentProcess->state = ProcessState::RUNNING;
        
        readyQueue.erase(readyQueue.begin() + selectedIndex);
    }

    return currentProcess;
}

bool RandomScheduler::isFinished() const {
    return currentProcess == nullptr && readyQueue.empty();
}

const std::vector<std::unique_ptr<Process>>& RandomScheduler::getProcesses() const {
    return processes;
}
