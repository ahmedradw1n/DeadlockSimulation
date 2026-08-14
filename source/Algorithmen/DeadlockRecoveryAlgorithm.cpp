#include "DeadlockRecoveryAlgorithm.h"

// Constructor initializes the algorithm with the given processes and resources
DeadlockRecoveryAlgorithm::DeadlockRecoveryAlgorithm(const QList<Process*>& processes, const QList<Resource*>& resources, DebugLogger* logger)
    : processes(processes), resources(resources), logger(logger) {
    initializeResourcesAndProcesses();
}

// Initialize resources and processes to create a deadlock scenario
void DeadlockRecoveryAlgorithm::initializeResourcesAndProcesses() {

    // Initialize resources with a default number of units
    for (Resource* resource : resources) {
        int totalUnits = 9; // Default number of units for each resource
        resource->setTotalUnits(totalUnits);
        resource->setAvailableUnits(totalUnits); // Initially, all units are available
    }

    // Initialize processes to create a deadlock scenario intentionally
    createDeadlockScenario();
}

// Create a scenario where deadlock occurs by assigning resources in a circular wait
void DeadlockRecoveryAlgorithm::createDeadlockScenario() {
    // Check if there are enough processes and resources to create a deadlock
    if (processes.size() < 2 || resources.size() < 2) {
        logAction("Not enough processes or resources to create a deadlock.");
        return;
    }

    // Example allocation to create a deadlock
    Process* p1 = processes[0];
    Process* p2 = processes[1];
    Resource* r1 = resources[0];
    Resource* r2 = resources[1];

    // Process 1 requests Resource 1
    p1->requestResource(r1, 5);  // Assuming r1 has a total of 10 units
    // Process 2 requests Resource 2
    p2->requestResource(r2, 5);  // Assuming r2 has a total of 10 units

    // Both processes now wait for the resources held by the other
    p1->requestResource(r2, 5);  // p1 now waits for r2
    p2->requestResource(r1, 5);  // p2 now waits for r1
}





// Detect if a deadlock is present in the system
bool DeadlockRecoveryAlgorithm::detectDeadlock() {
    logAction("Checking for deadlock...");
    return isCycleDetected(processes, resources);
}

// Check if a specific process is in deadlock
bool DeadlockRecoveryAlgorithm::isProcessInDeadlock(Process* process) {
    QMap<Resource*, int> requestedResources = process->getRequestedResources();
    for (Resource* resource : requestedResources.keys()) {
        Process* owner = findProcessOwningResource(resource);
        if (owner != nullptr && owner != process) {
            return true;  // Another process owns the resource needed by this process
        }
    }
    return false;
}



// Log actions for debugging and record-keeping
void DeadlockRecoveryAlgorithm::logAction(const QString& action) {
    if (logger) {
        logger->log(action); // Use DebugLogger for logging
    }
}





// Check for cycles in the resource allocation graph to detect deadlocks
bool DeadlockRecoveryAlgorithm::isCycleDetected(const QList<Process*>& processes, const QList<Resource*>& resources) {
    QMap<Process*, int> processState;   // State of processes during cycle detection
    QMap<Resource*, int> resourceState; // State of resources during cycle detection

    // Initialize process and resource states
    for (Process* process : processes) {
        processState[process] = 0; // 0 indicates unvisited
    }
    for (Resource* resource : resources) {
        resourceState[resource] = 0; // 0 indicates unvisited
    }

    // Perform DFS on each process to check for cycles
    for (Process* process : processes) {
        if (processState[process] == 0) {
            if (dfsDetectCycle(process, processState, resourceState)) {
                return true; // Cycle detected
            }
        }
    }

    return false; // No cycle detected
}

// Perform DFS to detect cycles in the resource allocation graph
bool DeadlockRecoveryAlgorithm::dfsDetectCycle(Process* process, QMap<Process*, int>& processState, QMap<Resource*, int>& resourceState) {
    processState[process] = 1; // Mark process as visited (in progress)

    QMap<Resource*, int> requestedResources = process->getRequestedResources();
    for (Resource* resource : requestedResources.keys()) {
        if (resourceState[resource] == 0) {
            resourceState[resource] = 1; // Mark resource as visited
            Process* owner = findProcessOwningResource(resource);
            if (owner != nullptr) {
                if (processState[owner] == 1) {
                    return true; // Cycle detected
                }
                if (processState[owner] == 0 && dfsDetectCycle(owner, processState, resourceState)) {
                    return true; // Cycle detected in a recursive call
                }
            }
            resourceState[resource] = 2; // Mark resource as fully explored
        } else if (resourceState[resource] == 1) {
            return true; // Cycle detected
        }
    }

    processState[process] = 2; // Mark process as fully explored
    return false; // No cycle detected
}

// Find the process currently holding a particular resource
Process* DeadlockRecoveryAlgorithm::findProcessOwningResource(Resource* resource) {
    for (Process* process : processes) {
        if (process->getAllocatedResources().contains(resource)) {
            return process; // Return the process that owns the resource
        }
    }
    return nullptr; // No process owns the resource
}
