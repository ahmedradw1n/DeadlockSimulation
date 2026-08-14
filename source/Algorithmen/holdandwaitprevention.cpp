#include "holdandwaitprevention.h"

// Constructor initializes the base class with processes and resources
HoldAndWaitPrevention::HoldAndWaitPrevention(const QList<Process*>& processes, const QList<Resource*>& resources, DebugLogger* logger)
    : DeadlockPreventionAlgorithmBase(processes, resources,logger){
    setupResourcesAndProcesses();
}

// Sets up the resources and processes with initial values
void HoldAndWaitPrevention::setupResourcesAndProcesses() {

    // Define the total units for each resource
    QList<int> resourceTotalUnits = {10, 5, 15}; // Total units available for each resource
    QMap<int, QMap<Resource*, int>> processMaxResources; // Max resources each process can use
    QMap<int, QMap<Resource*, int>> processRequestedResources; // Resources each process requests initially

    // Initialize maximum and requested resources for each process
    for (int i = 0; i < processes.size(); ++i) {
        QMap<Resource*, int> maxResources; // Maximum resources for this process
        QMap<Resource*, int> requestedResources; // Resources requested initially

        for (int j = 0; j < resources.size(); ++j) {
            Resource* resource = resources[j];
            int totalUnits = resourceTotalUnits[j];

            // Calculate maximum and requested units for this resource
            int maxUnits = (i + 1) * (j + 1); // Example maximum units that can be allocated
            int requestedUnits = maxUnits / 2; // Example requested units (half of maxUnits)

            maxResources[resource] = maxUnits;
            requestedResources[resource] = requestedUnits;

            // Initialize resource with total available units
            resource->setTotalUnits(totalUnits);
            resource->setAvailableUnits(totalUnits);
        }

        // Store the max and requested resources for each process
        processMaxResources[i] = maxResources;
        processRequestedResources[i] = requestedResources;
    }

    // Configure each process with its max resources and initial requests
    for (int i = 0; i < processes.size(); ++i) {
        Process* process = processes[i];
        process->setMaxResources(processMaxResources[i]);

        // Request initial resources for each process
        for (auto it = processRequestedResources[i].begin(); it != processRequestedResources[i].end(); ++it) {
            Resource* resource = it.key();
            int units = it.value();
            process->requestResource(resource, units);
        }
    }
}

// Execute the hold-and-wait prevention algorithm
bool HoldAndWaitPrevention::startAlgorithm() {

    bool allProcessesCompleted = true; // Flag to track if all processes have completed

    for (Process* process : processes) {
        QString state;
        switch (process->getState()) {
        case Process::RUNNING: state = "RUNNING"; break;
        case Process::WAITING: state = "WAITING"; break;
        case Process::TERMINATED: state = "TERMINATED"; break;
        default: state = "FINISHED"; break;
        }

        logger->log(QString("Processing Process ID: %1").arg(process->getId()));
        logger->log(QString("Current State: %1").arg(state));

        debugProcessResources(process); // Debugging output for current process resources

        // Try to allocate all requested resources at once
        QMap<Resource*, int> requestedResources = process->getRequestedResources();
        bool allResourcesAvailable = true;

        // Check if all requested resources are available
        for (auto it = requestedResources.begin(); it != requestedResources.end(); ++it) {
            Resource* resource = it.key();
            int units = it.value();
            if (resource->getAvailableUnits() < units) {
                allResourcesAvailable = false;
                logger->log(QString("Not enough units available for Resource ID: %1").arg(resource->getId()));
                break;
            }
        }

        // If all requested resources are available, allocate them
        if (allResourcesAvailable) {
            logger->log(QString("Allocating resources for Process ID: %1").arg(process->getId()));
            for (auto it = requestedResources.begin(); it != requestedResources.end(); ++it) {
                Resource* resource = it.key();
                int units = it.value();
                resource->allocate(units); // Allocate resources
                process->requestResource(resource, units);
                logger->log(QString("Allocated %1 units of Resource ID: %2 to Process ID: %3").arg(units).arg(resource->getId()).arg(process->getId()));
            }
            process->releaseAllResources(); // Assume the process has finished and releases all resources
            logger->log(QString("Process ID: %1 has finished and released all resources.").arg(process->getId()));
        } else {
            logger->log(QString("Process ID: %1 cannot proceed, waiting for resources.").arg(process->getId()));
            // If not all resources can be allocated, rollback and wait
            process->rollbackToPoint(process->getRollbackPoint()); // Rollback if allocation fails
            allProcessesCompleted = false;
        }
    }

    // Check if all processes have been completed
    if (allProcessesCompleted) {
        logger->log("All processes completed successfully.");
    } else {
        logger->log("Some processes could not be completed.");
    }

    return allProcessesCompleted;
}
