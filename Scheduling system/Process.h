#ifndef PROCESS_H
#define PROCESS_H

#include <string>

struct Process {
    std::string id;
    int arrivalTime;
    int burstTime;
    int priority;
    
    // Internal simulator tracking
    int remainingTime;
    int startTime;
    int completionTime;
    int turnaroundTime;
    int waitingTime;
    int responseTime;

    // A flag to check if the process has been started (for response time calculation)
    bool isStarted;

    Process(std::string pid, int at, int bt, int pr = 0) 
        : id(pid), arrivalTime(at), burstTime(bt), priority(pr), 
          remainingTime(bt), startTime(-1), completionTime(0), 
          turnaroundTime(0), waitingTime(0), responseTime(0), isStarted(false) {}
};

#endif // PROCESS_H
