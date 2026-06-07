#include "ProcessGenerator.h"

ProcessGenerator::ProcessGenerator(int minBurst, int maxBurst, int minIo, int maxIo, int maxPriority)
    : generator(std::random_device{}()),
      burstDist(minBurst, maxBurst),
      ioDist(minIo, maxIo),
      priorityDist(1, maxPriority),
      currentId(1) {}

Process ProcessGenerator::generate(int arrivalTime) {
    Process p;
    p.id = currentId++;
    p.arrivalTime = arrivalTime;
    p.burstTime = burstDist(generator);
    p.remainingTime = p.burstTime;
    p.ioBurstTime = ioDist(generator);
    p.priority = priorityDist(generator);
    p.waitingTime = 0;
    p.turnaroundTime = 0;
    p.state = ProcessState::NEW;
    return p;
}
