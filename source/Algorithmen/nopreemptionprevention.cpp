#include "nopreemptionprevention.h"

NoPreemptionPrevention::NoPreemptionPrevention(const QList<Process*>& processes, const QList<Resource*>& resources, DebugLogger* logger)
    : DeadlockPreventionAlgorithmBase(processes, resources,logger), anyProcessForced(false) {
    initializeResources();
}

bool NoPreemptionPrevention::startAlgorithm() {

    bool success = true;
    QList<Process*> processesToCheck = processes;
    QSet<Process*> forcedProcesses; // Set of processes that were forced to release resources

    while (!processesToCheck.isEmpty()) {
        Process* process = processesToCheck.takeFirst();
        debugProcessResources(process);
        QMap<Resource*, int> requestedResources = process->getRequestedResources();

        bool processForced = false;
        for (auto it = requestedResources.begin(); it != requestedResources.end(); ++it) {
            Resource* resource = it.key();
            int units = it.value();

            // Check if it's safe to preempt the resource
            if (!checkPreemptionSafety(process, resource)) {
                // If it's not safe, force the process to release all its resources
                if (!forceReleaseAllResources(process)) {
                    return false; // If releasing resources fails, exit the function
                }
                logForcedRelease(process); // Log the forced release action
                anyProcessForced = true; // Mark that a process was forced
                processForced = true;
                forcedProcesses.insert(process); // Add process to the set of forced processes
                break; // Break out of the loop to check the next process
            }
        }

        if (processForced) {
            // Re-add the process to the list if it was forced and needs to be checked again
            if (!forcedProcesses.contains(process)) {
                processesToCheck.append(process); // Add process back to the list for further checks
            }
        }
    }

    // Check if at least one process can still proceed
    bool anyProcessCanProceed = false;
    for (Process* process : processes) {
        if (!forcedProcesses.contains(process)) {
            anyProcessCanProceed = true;
            break;
        }
    }

    return success && anyProcessCanProceed;
}


bool NoPreemptionPrevention::forceReleaseAllResources(Process* process) {

    bool success = true;
    // Iterate through all resources allocated to the process and release them
    for (Resource* resource : process->getAllocatedResources().keys()) {
        success &= forceReleaseResource(process, resource); // Attempt to release each resource
    }
    return success;
}

bool NoPreemptionPrevention::forceReleaseResource(Process* process, Resource* resource) {

    // Check if the process has the resource allocated and release it if possible
    if (process->getAllocatedResources().contains(resource)) {
        int units = process->getAllocatedResources()[resource];
        process->releaseResource(resource, units);
        return true;
    }
    return false;
}

bool NoPreemptionPrevention::checkPreemptionSafety(Process* process, Resource* resource) {

    // Check if releasing this resource would allow any process to continue
    int availableUnits = resource->getAvailableUnits();
    int requiredUnits = process->getRequestedResources()[resource];

    // Iterate over all processes to see if any can proceed with the available units
    for (Process* p : processes) {
        if (p != process && p->getRequestedResources().contains(resource)) {
            if (p->getRequestedResources()[resource] <= availableUnits) {
                return true; // This process can proceed if this resource is released
            }
        }
    }

    return false; // No process can proceed if this resource is released
}

void NoPreemptionPrevention::initializeResources() {

    // Initialize resources with a fixed number of units
    int fixedTotalUnits = 5; // Fixed total units for each resource
    for (Resource* resource : resources) {
        resource->setTotalUnits(fixedTotalUnits);
        resource->setAvailableUnits(fixedTotalUnits);
    }

    // Configure processes with resources such that preemption is guaranteed
    for (Process* process : processes) {
        QMap<Resource*, int> maxResources;
        QMap<Resource*, int> allocatedResources;

        for (Resource* resource : resources) {
            int fixedMaxUnits = 6;  // Set max resources needed to more than total available units
            int fixedAllocatedUnits = 1; // Set initial allocated units to a low number

            maxResources[resource] = fixedMaxUnits; // Maximum resources needed is more than available
            allocatedResources[resource] = fixedAllocatedUnits; // Start with some allocation

            // Request more units than available to ensure preemption
            process->requestResource(resource, fixedMaxUnits - fixedAllocatedUnits);
        }

        process->setMaxResources(maxResources);

        // Allocate some resources to the process initially
        for (auto it = allocatedResources.begin(); it != allocatedResources.end(); ++it) {
            process->requestResource(it.key(), it.value());
        }
    }
}

void NoPreemptionPrevention::logForcedRelease(Process* process) {
    if (logger) {
        logger->log(QString("Process ID:%1 was forced to release its resources.").arg(process->getId()));
    }
}

bool NoPreemptionPrevention::wasAnyProcessForced() const {
    return anyProcessForced;
}
