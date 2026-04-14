#include <iostream>
#include <vector>
#include "Process.h"
#include "SchedulerAlgorithms.h"

int main() {
    std::vector<Process> processes;
    int choice;

    std::cout << "CPU Scheduling Simulator\n";
    std::cout << "1. Run specific algorithms with hardcoded test data\n";
    std::cout << "2. Enter custom process data\n";
    std::cout << "Select option: ";
    
    // For automated testing via script/cmake running directly, default to 1 if no input
    if (!(std::cin >> choice)) {
        choice = 1;
    }

    if (choice == 1) {
        // Standard test processes data (Arrival Time, Burst Time, Priority)
        // Priorities: lower number means higher priority.
        processes.push_back(Process("P1", 0, 8, 3));
        processes.push_back(Process("P2", 1, 4, 1));
        processes.push_back(Process("P3", 2, 9, 4));
        processes.push_back(Process("P4", 3, 5, 2));
        processes.push_back(Process("P5", 4, 2, 5));
    } else {
        int numProcesses;
        std::cout << "Enter number of processes: ";
        std::cin >> numProcesses;

        for (int i = 0; i < numProcesses; ++i) {
            std::string id;
            int at, bt, pr;
            std::cout << "Enter (ID ArrivalTime BurstTime Priority) for process " << (i + 1) << ": ";
            std::cin >> id >> at >> bt >> pr;
            processes.push_back(Process(id, at, bt, pr));
        }
    }

    std::cout << "\nRunning all simulations to compare metrics...\n";

    // Run FCFS
    SchedulerAlgorithms::simulateFCFS(processes);

    // Run SJF
    SchedulerAlgorithms::simulateSJF(processes);

    // Run Priority
    SchedulerAlgorithms::simulatePriority(processes);

    // Run Round Robin (Quantum = 4 for test, you can make this variable)
    int quantum = 4;
    SchedulerAlgorithms::simulateRoundRobin(processes, quantum);

    return 0;
}
