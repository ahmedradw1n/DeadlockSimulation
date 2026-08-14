#include "abortalgorithm.h"

AbortAlgorithm::AbortAlgorithm(const QList<Process*>& processes, const QList<Resource*>& resources, DebugLogger* logger)
    : DeadlockRecoveryAlgorithm(processes,resources,logger){}


bool AbortAlgorithm::startAlgorithm() {

    logAction("Starting deadlock detection and recovery algorithm by aborting.");

    // Detect and resolve deadlock if detected
    if (detectDeadlock()) {
        resolveDeadlock();
    } else {
        logAction("No deadlock detected.");
    }


    return !detectDeadlock();  // Return true if the deadlock was resolved
}

// Resolve detected deadlock by selecting processes to rollback or AbortAlgorithm
void AbortAlgorithm::resolveDeadlock() {
    QList<Process*> deadlockedProcesses;

    if (detectDeadlock()) {
        // Identify processes that are in deadlock
        for (Process* process : processes) {
            if (isProcessInDeadlock(process)) {
                deadlockedProcesses.append(process);
            }
        }
    }

    if (!deadlockedProcesses.isEmpty()) {
        logAction("Deadlock detected. Attempting to resolve...");

        // Sort processes based on priority to decide which to rollback or abort first
        std::sort(deadlockedProcesses.begin(), deadlockedProcesses.end(),
                  [](Process* p1, Process* p2) {
                      return p1->getPriority() < p2->getPriority();
                  });

        // Attempt to resolve the deadlock by rolling back or aborting processes
        for (Process* process : deadlockedProcesses) {
            if (detectDeadlock()){
                abortProcess(process);  // Abort process if no other options are available
            }

            if (!detectDeadlock()) {
                logAction("Deadlock resolved.");
                break;
            }
        }
        // If deadlock still persists, abort all deadlocked processes
        if (detectDeadlock()) {
            abortAllDeadlockedProcesses(deadlockedProcesses);
            logAction("All deadlocked processes aborted.");
        }
    } else {
        logAction("No processes found in a deadlock state.");
    }
}

// Abort a process and release its resources
void AbortAlgorithm::abortProcess(Process* process) {
    process->releaseAllResources();
    processes.removeOne(process);
    logAction(QString("Process %1 aborted").arg(process->getId()));
    delete process;
}

// Abort all processes involved in a deadlock
void AbortAlgorithm::abortAllDeadlockedProcesses(QList<Process*>& deadlockedProcesses) {
    for (Process* process : deadlockedProcesses) {
        abortProcess(process);
    }
}
