#include "SchedulerAlgorithms.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <queue>

// Comparator for SJF (Shortest Job First) Priority Queue - Min Heap based on burst time
struct SJFCompare {
    bool operator()(Process* const& p1, Process* const& p2) {
        // If burst times are same, prioritize by arrival time
        if (p1->burstTime == p2->burstTime) {
            return p1->arrivalTime > p2->arrivalTime;
        }
        return p1->burstTime > p2->burstTime;
    }
};

// Comparator for Priority Scheduling - Min Heap based on priority (lower number = higher priority)
struct PriorityCompare {
    bool operator()(Process* const& p1, Process* const& p2) {
        // If priorities are same, prioritize by arrival time
        if (p1->priority == p2->priority) {
            return p1->arrivalTime > p2->arrivalTime;
        }
        return p1->priority > p2->priority;
    }
};

void SchedulerAlgorithms::simulateFCFS(std::vector<Process> processes) {
    if (processes.empty()) return;

    // Sort by arrival time
    std::sort(processes.begin(), processes.end(), [](const Process& a, const Process& b) {
        if(a.arrivalTime == b.arrivalTime) return a.id < b.id;
        return a.arrivalTime < b.arrivalTime;
    });

    int currentTime = 0;

    for (auto& process : processes) {
        if (currentTime < process.arrivalTime) {
            currentTime = process.arrivalTime; // CPU is idle
        }

        process.startTime = currentTime;
        process.responseTime = process.startTime - process.arrivalTime;
        
        // Execute process
        currentTime += process.burstTime;
        
        process.completionTime = currentTime;
        process.turnaroundTime = process.completionTime - process.arrivalTime;
        process.waitingTime = process.turnaroundTime - process.burstTime;
    }

    printMetrics("First-Come, First-Served (FCFS)", processes);
}

void SchedulerAlgorithms::simulateSJF(std::vector<Process> processes) {
    if (processes.empty()) return;

    // Sort initially by arrival time to track arrivals easily
    std::sort(processes.begin(), processes.end(), [](const Process& a, const Process& b) {
        return a.arrivalTime < b.arrivalTime;
    });

    int currentTime = 0;
    int completedCount = 0;
    int n = processes.size();
    int currentProcessIndex = 0;
    
    std::priority_queue<Process*, std::vector<Process*>, SJFCompare> readyQueue;

    while (completedCount < n) {
        // Add all processes that have arrived up to currentTime to readyQueue
        while (currentProcessIndex < n && processes[currentProcessIndex].arrivalTime <= currentTime) {
            readyQueue.push(&processes[currentProcessIndex]);
            currentProcessIndex++;
        }

        if (readyQueue.empty()) {
            // CPU is idle, advance time
            currentTime = processes[currentProcessIndex].arrivalTime;
            continue;
        }

        // Pop process with shortest burst time
        Process* p = readyQueue.top();
        readyQueue.pop();

        p->startTime = currentTime;
        p->responseTime = p->startTime - p->arrivalTime;

        currentTime += p->burstTime;
        
        p->completionTime = currentTime;
        p->turnaroundTime = p->completionTime - p->arrivalTime;
        p->waitingTime = p->turnaroundTime - p->burstTime;

        completedCount++;
    }

    printMetrics("Shortest Job First (Non-Preemptive)", processes);
}

void SchedulerAlgorithms::simulatePriority(std::vector<Process> processes) {
    if (processes.empty()) return;

    // Sort initially by arrival time
    std::sort(processes.begin(), processes.end(), [](const Process& a, const Process& b) {
        return a.arrivalTime < b.arrivalTime;
    });

    int currentTime = 0;
    int completedCount = 0;
    int n = processes.size();
    int currentProcessIndex = 0;
    
    std::priority_queue<Process*, std::vector<Process*>, PriorityCompare> readyQueue;

    while (completedCount < n) {
        while (currentProcessIndex < n && processes[currentProcessIndex].arrivalTime <= currentTime) {
            readyQueue.push(&processes[currentProcessIndex]);
            currentProcessIndex++;
        }

        if (readyQueue.empty()) {
            currentTime = processes[currentProcessIndex].arrivalTime;
            continue;
        }

        Process* p = readyQueue.top();
        readyQueue.pop();

        p->startTime = currentTime;
        p->responseTime = p->startTime - p->arrivalTime;

        currentTime += p->burstTime;
        
        p->completionTime = currentTime;
        p->turnaroundTime = p->completionTime - p->arrivalTime;
        p->waitingTime = p->turnaroundTime - p->burstTime;

        completedCount++;
    }

    printMetrics("Priority Scheduling (Non-Preemptive)", processes);
}

void SchedulerAlgorithms::simulateRoundRobin(std::vector<Process> processes, int timeQuantum) {
    if (processes.empty()) return;

    // Sort by arrival time
    std::sort(processes.begin(), processes.end(), [](const Process& a, const Process& b) {
        return a.arrivalTime < b.arrivalTime;
    });

    int currentTime = 0;
    int completedCount = 0;
    int n = processes.size();
    int currentProcessIndex = 0;
    
    std::queue<Process*> readyQueue;

    // Add first arrived process(es) at time 0
    currentTime = processes[0].arrivalTime;
    while (currentProcessIndex < n && processes[currentProcessIndex].arrivalTime <= currentTime) {
        readyQueue.push(&processes[currentProcessIndex]);
        currentProcessIndex++;
    }

    while (completedCount < n) {
        if (readyQueue.empty()) {
            currentTime = processes[currentProcessIndex].arrivalTime;
            while (currentProcessIndex < n && processes[currentProcessIndex].arrivalTime <= currentTime) {
                readyQueue.push(&processes[currentProcessIndex]);
                currentProcessIndex++;
            }
            continue;
        }

        Process* p = readyQueue.front();
        readyQueue.pop();

        if (!p->isStarted) {
            p->startTime = currentTime;
            p->responseTime = p->startTime - p->arrivalTime;
            p->isStarted = true;
        }

        int execTime = std::min(timeQuantum, p->remainingTime);
        currentTime += execTime;
        p->remainingTime -= execTime;

        // Any new processes arrived during the current process execution?
        while (currentProcessIndex < n && processes[currentProcessIndex].arrivalTime <= currentTime) {
            readyQueue.push(&processes[currentProcessIndex]);
            currentProcessIndex++;
        }

        if (p->remainingTime > 0) {
            // Push back to queue if not finished
            readyQueue.push(p);
        } else {
            p->completionTime = currentTime;
            p->turnaroundTime = p->completionTime - p->arrivalTime;
            p->waitingTime = p->turnaroundTime - p->burstTime;
            completedCount++;
        }
    }

    printMetrics("Round Robin (Quantum = " + std::to_string(timeQuantum) + ")", processes);
}

void SchedulerAlgorithms::sortByOriginalID(std::vector<Process>& processes) {
    std::sort(processes.begin(), processes.end(), [](const Process& a, const Process& b) {
        return a.id < b.id;
    });
}

void SchedulerAlgorithms::printMetrics(const std::string& algorithmName, const std::vector<Process>& processes) {
    std::cout << "\n=======================================================\n";
    std::cout << "Algorithm: " << algorithmName << "\n";
    std::cout << "=======================================================\n";
    std::cout << std::left << std::setw(8) << "PID" 
              << std::setw(12) << "Arrival" 
              << std::setw(12) << "Burst" 
              << std::setw(12) << "Priority" 
              << std::setw(15) << "Completion" 
              << std::setw(15) << "Turnaround" 
              << std::setw(15) << "Waiting"
              << std::setw(15) << "Response" << "\n";
    std::cout << "-------------------------------------------------------------------------------------------------------\n";

    double totalTurnaround = 0, totalWaiting = 0, totalResponse = 0;
    
    // Create a copy to sort for display
    std::vector<Process> sortedPrint = processes;
    sortByOriginalID(sortedPrint);

    for (const auto& p : sortedPrint) {
        std::cout << std::left << std::setw(8) << p.id 
                  << std::setw(12) << p.arrivalTime 
                  << std::setw(12) << p.burstTime 
                  << std::setw(12) << p.priority 
                  << std::setw(15) << p.completionTime 
                  << std::setw(15) << p.turnaroundTime 
                  << std::setw(15) << p.waitingTime
                  << std::setw(15) << p.responseTime << "\n";
        
        totalTurnaround += p.turnaroundTime;
        totalWaiting += p.waitingTime;
        totalResponse += p.responseTime;
    }

    int n = processes.size();
    std::cout << "-------------------------------------------------------------------------------------------------------\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Average Turnaround Time: " << (totalTurnaround / n) << "\n";
    std::cout << "Average Waiting Time:    " << (totalWaiting / n) << "\n";
    std::cout << "Average Response Time:   " << (totalResponse / n) << "\n";
    std::cout << "=======================================================\n";
}
