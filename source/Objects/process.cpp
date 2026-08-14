#include "process.h"

// Constructor to initialize a process with resources
Process::Process(int id, int priority, const QList<Resource*>& resourceList)
    : id(id), priority(priority), state(WAITING), rollbackPoint(0) {
    initializeResources(resourceList); // Initialize resources for this process
}

// Constructor to initialize a process without resources
Process::Process(int id, int priority)
    : id(id), priority(priority), state(WAITING), rollbackPoint(0) {

}

// Returns the process ID as a QString
QString Process::getId() const {
    return QString::number(id);
}

// Request a specified number of resource units
void Process::requestResource(Resource* resource, int units) {
    setRollbackPoint(rollbackHistory.size()); // Set rollback point in case of future undo

    if (units <= 0) {
        return; // Invalid request, no units to request
    }

    // Add the requested units to the request history
    if (requestedResources.contains(resource)) {
        requestedResources[resource] += units;
    } else {
        requestedResources[resource] = units;
        resourceRequestOrder.append(resource);
    }

    // Check if enough units are available for allocation
    int availableUnits = resource->getAvailableUnits();
    int requestedUnits = requestedResources[resource];

    if (availableUnits >= requestedUnits) {
        // Allocate the resources if available
        if (resource->allocate(requestedUnits)) {
            allocatedResources[resource] = requestedUnits; // Track allocated resources
            requestedResources.remove(resource); // Remove from requested as it is now allocated
            state = RUNNING; // Process is now running as resources are allocated
        }
    } else {
        // Not enough units available, process must wait
        state = WAITING;
    }
}

// Release a specified number of resource units
void Process::releaseResource(Resource* resource, int units) {
    if (allocatedResources.contains(resource)) {
        allocatedResources[resource] -= units; // Reduce allocated units
        if (allocatedResources[resource] <= 0) {
            allocatedResources.remove(resource); // Remove resource if no units are allocated
        }
        resource->release(units); // Release units back to the resource
    }
}

// Set a rollback point for the current process state
void Process::setRollbackPoint(int rollbackPoint) {
    this->rollbackPoint = rollbackPoint;
    rollbackHistory.append(allocatedResources); // Save current state for rollback
}

// Rollback the process to a previous state
void Process::rollbackToPoint(int rollbackPoint) {
    if (rollbackPoint < rollbackHistory.size()) {
        allocatedResources = rollbackHistory[rollbackPoint]; // Restore to previous state
    }
}

// Get the process priority
int Process::getPriority() const {
    return priority;
}

// Set a new priority for the process
void Process::setPriority(int priority) {
    this->priority = priority;
}

// Get the resources that have been requested but not yet allocated
QMap<Resource*, int> Process::getRequestedResources() const {
    return requestedResources;
}

// Get the resources that have been allocated to the process
QMap<Resource*, int> Process::getAllocatedResources() const {
    return allocatedResources;
}

// Get the maximum resources this process can request
QMap<Resource*, int> Process::getMaxResources() const {
    return maxResources;
}

// Set the maximum resources this process can request
void Process::setMaxResources(const QMap<Resource*, int>& maxResources) {
    this->maxResources = maxResources;
}

// Save the current priority as the original priority
void Process::saveOriginalPriority() {
    originalPriority = priority;
}

// Restore the original priority of the process
void Process::restoreOriginalPriority() {
    priority = originalPriority;
}

// Get the current rollback point
int Process::getRollbackPoint() const {
    return rollbackPoint;
}

// Release all resources allocated to the process
void Process::releaseAllResources() {
    for (auto it = allocatedResources.begin(); it != allocatedResources.end(); ++it) {
        Resource* resource = it.key();
        int unitsAllocated = it.value();
        resource->release(unitsAllocated); // Release allocated units back to the resource
    }
    allocatedResources.clear(); // Clear all allocated resources
    state = FINISHED; // Process is now finished
}

// Initialize resources for this process
void Process::initializeResources(const QList<Resource*>& resourceList) {
    QRandomGenerator rng; // Random number generator

    // Clear previous resource allocations
    maxResources.clear();
    allocatedResources.clear();
    resourceRequestOrder.clear();
    requestedResources.clear();

    // Generate maxResources and requestedResources randomly
    for (Resource* resource : resourceList) {
        int maxUnits = rng.bounded(1, resource->getTotalUnits() + 1); // Random max units between 1 and total units
        maxResources[resource] = maxUnits;

        // Generate allocatedResources based on maxUnits
        int allocatedUnits = rng.bounded(0, maxUnits + 1); // Randomly allocate units up to maxUnits
        requestResource(resource, allocatedUnits);
    }
}

// Get the current state of the process
Process::ProcessState Process::getState() const {
    return state;
}

// Set a new state for the process
void Process::setState(ProcessState newState) {
    state = newState;
}
