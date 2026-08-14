#ifndef INTERRUPTIONALGORITHM_H
#define INTERRUPTIONALGORITHM_H
#include "DeadlockRecoveryAlgorithm.h"
#include <QMutex>
#include <QMutexLocker>
#include <QList>
#include <QMap>
#include <QString>
#include <iostream>

/**
 * @class interruption
 * @brief Implements a deadlock recovery algorithm that interrupts and resumes processes to resolve deadlocks.
 *
 * The `interruption` class inherits from the `DeadlockRecoveryAlgorithm` base class and provides
 * a specific strategy for handling deadlocks in a system by interrupting and resuming processes
 * based on their priorities.
 *
 * This class utilizes a list of processes and resources to manage the state of the system and
 * determine when and how to interrupt or resume a process. The interruption is intended to help
 * resolve deadlocks by temporarily lowering the priority of a process, thereby freeing up resources
 * that can be used by other processes to continue their execution.
 *
 */
class interruption: public DeadlockRecoveryAlgorithm
{
public:

    /**
     * @brief Constructs an interruption algorithm instance.
     *
     * @param processes A list of pointers to processes in the system.
     * @param resources A list of pointers to resources in the system.
     * @param logger A pointer to a debug logger for logging events and actions.
     */
    interruption(const QList<Process*>& processes, const QList<Resource*>& resources, DebugLogger* logger);

    /**
     * @brief Determines if a process can be interrupted based on its priority.
     *
     * @param process The process to check.
     * @return True if the process can be interrupted, otherwise false.
     */
    bool canInterruptProcess(Process* process);

    /**
     * @brief Interrupts a process by lowering its priority.
     *
     * @param process The process to interrupt.
     */
    void interruptProcess(Process* process);

    /**
     * @brief Resumes a process by restoring its original priority.
     *
     * @param process The process to resume.
     */
    void resumeProcess(Process* process);

    /**
     * @brief Overrides the pure virtual function to resolve the detected deadlock.
     */
    void resolveDeadlock() override;

    /**
     * @brief Overrides the pure virtual function to start the deadlock detection and recovery algorithm.
     *
     * @return True if the deadlock was resolved, otherwise false.
     */
    bool startAlgorithm() override;
private:
    QMap<Resource*, int> allocatedResourcesForInterruption; /**< Stores resources and their allocation count for interruption handling. */

};

#endif // INTERRUPTIONALGORITHM_H
