#pragma once

#include "Process.h"
#include <random>

class ProcessGenerator {
private:
    std::mt19937 generator;
    std::uniform_int_distribution<int> burstDist;
    std::uniform_int_distribution<int> ioDist;
    std::uniform_int_distribution<int> priorityDist;
    int currentId;

public:
    ProcessGenerator(int minBurst, int maxBurst, int minIo, int maxIo, int maxPriority);
    Process generate(int arrivalTime);
};
