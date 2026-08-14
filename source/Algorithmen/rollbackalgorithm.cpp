#include "rollbackalgorithm.h"

rollback::rollback(const QList<Process*>& processes, const QList<Resource*>& resources, DebugLogger* logger)
    : DeadlockRecoveryAlgorithm(processes,resources,logger){}


bool rollback::startAlgorithm() {

    logAction("Starting deadlock detection and recovery algorithm by rolling back.");

    // Detect and resolve deadlock if detected
    if (detectDeadlock()) {
        resolveDeadlock();
    } else {
        logAction("No deadlock detected.");
    }


    return !detectDeadlock();  // Return true if the deadlock was resolved
}


// Roll back the process to a previous safe state
void rollback::rollbackProcess(Process* process, int rollbackPoint) {
    process->rollbackToPoint(rollbackPoint);
    logAction(QString("Process %1 rolled back to point %2").arg(process->getId()).arg(rollbackPoint));
}


// Resolve detected deadlock by selecting processes to rollback or abort
void rollback::resolveDeadlock() {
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
            if (process->getRollbackPoint() > 0) {
                rollbackProcess(process, process->getRollbackPoint()-1);
            }
            // Check if deadlock is resolved
            if (!detectDeadlock()) {
                logAction("Deadlock resolved.");
                break;
            }else{
                logAction("Deadlock not resolved.");

            }
        }


    } else {
        logAction("No processes found in a deadlock state.");
    }
}
