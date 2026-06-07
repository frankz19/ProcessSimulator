#include "RoundRobinScheduler.h"

RoundRobinScheduler::RoundRobinScheduler(int timeQuantum)
    : currentProcess(nullptr), quantum(timeQuantum), currentQuantumTicks(0) {}

void RoundRobinScheduler::addProcess(const Process& process) {
    processes.push_back(std::make_unique<Process>(process));
    readyQueue.push_back(processes.back().get());
}

Process* RoundRobinScheduler::tick() {
 
    for (auto& p : processes) {
        if (p->state == ProcessState::BLOCKED) {
            p->ioBurstTime--;
            if (p->ioBurstTime <= 0) {
                p->state = ProcessState::READY;
                readyQueue.push_back(p.get());
            }
        }
    }


    if (currentProcess != nullptr) {
        currentProcess->remainingTime--;
        currentQuantumTicks++;


        bool needsIO = (currentProcess->remainingTime == currentProcess->burstTime / 2 && currentProcess->ioBurstTime > 0);

        if (currentProcess->remainingTime <= 0) {
            currentProcess->state = ProcessState::TERMINATED;
            currentProcess = nullptr;
            currentQuantumTicks = 0;
        } else if (needsIO) {
            currentProcess->state = ProcessState::BLOCKED;
            currentProcess = nullptr;
            currentQuantumTicks = 0;
        } else if (currentQuantumTicks >= quantum) {
            currentProcess->state = ProcessState::READY;
            readyQueue.push_back(currentProcess);
            currentProcess = nullptr;
            currentQuantumTicks = 0;
        }
    }


    if (currentProcess == nullptr && !readyQueue.empty()) {
        currentProcess = readyQueue.front();
        currentProcess->state = ProcessState::RUNNING;
        readyQueue.pop_front();
        currentQuantumTicks = 0;
    }

    return currentProcess;
}

bool RoundRobinScheduler::isFinished() const {
    bool allFinished = true;
    for (const auto& p : processes) {
        if (p->state != ProcessState::TERMINATED) {
            allFinished = false;
            break;
        }
    }
    return currentProcess == nullptr && readyQueue.empty() && allFinished;
}

const std::vector<std::unique_ptr<Process>>& RoundRobinScheduler::getProcesses() const {
    return processes;
}