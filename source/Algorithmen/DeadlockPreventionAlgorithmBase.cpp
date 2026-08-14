// DeadlockPreventionAlgorithmBase.cpp

#include "DeadlockPreventionAlgorithmBase.h"

// Constructor for initializing processes and resources
DeadlockPreventionAlgorithmBase::DeadlockPreventionAlgorithmBase(const QList<Process*>& processes, const QList<Resource*>& resources, DebugLogger* logger)
    : processes(processes), resources(resources), logger(logger) {
    initializeResourceOrder();
}

// Initialize the order of resources to prevent circular wait conditions
void DeadlockPreventionAlgorithmBase::initializeResourceOrder() {

    int order = 0;
    for (Resource* resource : resources) {
        resourceOrder[resource->getId()] = order++; // Assign an incremental order to each resource based on its ID
    }
}

// Check if a process requests a resource in the correct order to prevent deadlock
bool DeadlockPreventionAlgorithmBase::isRequestInOrder(Process* process, Resource* resource) {

    QList<Resource*> requestedResources = process->getRequestedResources().keys();
    int resourceId = resource->getId(); // Get the ID of the resource to be checked

    // Iterate through the requested resources of the process
    for (Resource* r : requestedResources) {
        int rId = r->getId(); // Get the ID of the currently iterated resource

        // Check if both resources are in the order list and if the requested order is correct
        if (resourceOrder.contains(rId) && resourceOrder.contains(resourceId) &&
            resourceOrder[rId] > resourceOrder[resourceId]) {
            return false; // Resource is requested in the wrong order
        }
    }
    return true; // All requests are in the correct order
}

// Debug function to print out the resources allocated to a process
void DeadlockPreventionAlgorithmBase::debugProcessResources(Process* process) {
    if (logger) {
        logger->log("Process ID: " + process->getId());
        logger->log("Priority: " + QString::number(process->getPriority()));

        QMap<Resource*, int> allocatedResources = process->getAllocatedResources();
        for (auto it = allocatedResources.begin(); it != allocatedResources.end(); ++it) {
            logger->log("  Resource ID: " + QString::number(it.key()->getId()) + " Allocated Units: " + QString::number(it.value()));
        }
    }
}

