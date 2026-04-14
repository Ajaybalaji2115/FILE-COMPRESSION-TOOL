#ifndef SCHEDULERALGORITHMS_H
#define SCHEDULERALGORITHMS_H

#include <vector>
#include "Process.h"

class SchedulerAlgorithms {
public:
    // Simulated scheduling algorithms
    static void simulateFCFS(std::vector<Process> processes);
    static void simulateSJF(std::vector<Process> processes); // Non-preemptive
    static void simulatePriority(std::vector<Process> processes); // Non-preemptive
    static void simulateRoundRobin(std::vector<Process> processes, int timeQuantum);

private:
    // Helper function to print results
    static void printMetrics(const std::string& algorithmName, const std::vector<Process>& processes);
    
    // Sort processes back by original given order or ID for consistent printing
    static void sortByOriginalID(std::vector<Process>& processes);
};

#endif // SCHEDULERALGORITHMS_H
