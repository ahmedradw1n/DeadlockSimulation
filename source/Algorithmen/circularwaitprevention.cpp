// CircularWaitPrevention.cpp

#include "circularwaitprevention.h"

// Constructor that initializes the base class with processes and resources
CircularWaitPrevention::CircularWaitPrevention(const QList<Process*>& processes, const QList<Resource*>& resources, DebugLogger* logger)
    : DeadlockPreventionAlgorithmBase(processes, resources, logger) {
    initializeResourcesAndProcesses(); // Initialize resources and processes
}

// Executes the Circular Wait Prevention algorithm
bool CircularWaitPrevention::startAlgorithm() {

    for (Process* process : processes) {
        debugProcessResources(process); // Log or debug the resources of the process

        if (!assignResourceInOrder(process, resources)) {
            return false; // Deadlock prevention failed if resource assignment fails
        }
    }
    return true; // All processes and resources were safely processed
}

// Assign resources to a process in a specific order
bool CircularWaitPrevention::assignResourceInOrder(Process* process, const QList<Resource*>& resources) {

    for (Resource* resource : process->getRequestedResources().keys()) {
        if (!resources.contains(resource)) {
            return false; // Resource is not available
        }

        // Check if the request is in the correct order to prevent circular wait
        if (!isRequestInOrder(process, resource)) {
            logger->log(QString("Resource request not in order for process ID: %1").arg(process->getId()));
            return false; // Request is not in the correct order
        }
    }
    return true; // All resource requests are available and in the correct order
}

// Initialize resources and processes with example values
void CircularWaitPrevention::initializeResourcesAndProcesses() {

    // Assign fixed values to resources (e.g., total and available units)
    for (Resource* resource : resources) {
        int totalUnits = 10; // Example fixed value for total units of each resource
        resource->setTotalUnits(totalUnits);
        resource->setAvailableUnits(totalUnits);
    }

    // Assign fixed values to processes (e.g., max resources and initial requests)
    for (Process* process : processes) {
        QMap<Resource*, int> maxResources;
        for (Resource* resource : resources) {
            int maxUnits = 5; // Example fixed value for maximum units each process can request
            maxResources[resource] = maxUnits;
        }
        process->setMaxResources(maxResources); // Set the maximum resources for each process

        // Initialize resource request for each process
        for (Resource* resource : resources) {
            int requestUnits = 2; // Example fixed value for requested units
            process->requestResource(resource, requestUnits); // Process requests resource
        }
    }
}
