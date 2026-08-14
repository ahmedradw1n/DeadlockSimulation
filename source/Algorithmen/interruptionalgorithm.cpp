#include "interruptionalgorithm.h"

interruption::interruption(const QList<Process*>& processes, const QList<Resource*>& resources, DebugLogger* logger)
    : DeadlockRecoveryAlgorithm(processes,resources,logger){}


bool interruption::startAlgorithm() {

    logAction("Starting deadlock detection and recovery algorithm by interrupting.");

    // Detect and resolve deadlock if detected
    if (detectDeadlock()) {
        resolveDeadlock();
    } else {
        logAction("No deadlock detected.");
    }


    return !detectDeadlock();  // Return true if the deadlock was resolved
}

// Resolve detected deadlock by selecting processes to rollback or abort
// Resolve detected deadlock by selecting processes to rollback or abort
void interruption::resolveDeadlock() {
    QList<Process*> deadlockedProcesses;

        // Identify processes that are in deadlock
        for (Process* process : processes) {
            if (isProcessInDeadlock(process)) {
                deadlockedProcesses.append(process);
            }
        }


    if (!deadlockedProcesses.isEmpty()) {
        logAction("Deadlock detected. Attempting to resolve...");

        // Sort processes based on priority.
        std::sort(deadlockedProcesses.begin(), deadlockedProcesses.end(),
                  [](Process* p1, Process* p2) {
                      return p1->getPriority() < p2->getPriority();
                  });

        // Attempt to resolve the deadlock by aborting processes
        for (Process* process : deadlockedProcesses) {
                if(canInterruptProcess(process)) {
                    interruptProcess(process);
                    if(!detectDeadlock()){
                        logAction("Other involved processes in deadlock could be completed.");
                        logAction("completing other processes..");

                        // After interrupting the process, allocate resources to other processes to complete them
                        for (Process* otherProcess : deadlockedProcesses) {
                            if (otherProcess != process) {
                                QMap<Resource*, int> neededResources = otherProcess->getRequestedResources();

                                // Allocate needed resources to the other process if available
                                for (auto it = neededResources.begin(); it != neededResources.end(); ++it) {
                                    Resource* resource = it.key();
                                    int neededUnits = it.value();

                                    // Check if the resource has enough units available after interruption
                                    if (resource->getAvailableUnits() >= neededUnits) {
                                        otherProcess->requestResource(resource, neededUnits);
                                        logAction(QString("Process %1 completed").arg(otherProcess->getId()));
                                    }
                                }

                                otherProcess->releaseAllResources();
                                deadlockedProcesses.removeOne(otherProcess);
                                processes.removeOne(otherProcess);
                            }
                        }
                    }

                }
                if(!detectDeadlock()){
                    logAction("There is no deadlock more.");
                    logAction("Interrupted process could be resumed.");

                    resumeProcess(process);
                    logAction("Deadlock resolved.");

                }

        }
    } else {
        logAction("No processes found in a deadlock state.");
    }
}
// Interrupt a process to resolve deadlock
void interruption::interruptProcess(Process* process) {
    process->saveOriginalPriority();
    allocatedResourcesForInterruption = process->getAllocatedResources();
    process->releaseAllResources();
    process->setPriority(-1);  // Lower priority to interrupt the process
    logAction(QString("Process %1 interrupted").arg(process->getId()));

}

// Resume an interrupted process by restoring its priority
void interruption::resumeProcess(Process* process) {
    process->restoreOriginalPriority();
    for (auto it = allocatedResourcesForInterruption.begin(); it != allocatedResourcesForInterruption.end(); ++it) {
        process->requestResource(it.key(),it.value());
    }
    logAction(QString("Process %1 resumed").arg(process->getId()));
}

// Check if the process can be interrupted based on its priority
bool interruption::canInterruptProcess(Process* process) {
    return process->getPriority() > 1;
}
