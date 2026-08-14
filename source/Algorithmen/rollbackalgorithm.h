#ifndef ROLLBACKALGORITHM_H
#define ROLLBACKALGORITHM_H
#include "DeadlockRecoveryAlgorithm.h"
#include <QMutex>
#include <QMutexLocker>
#include <QList>
#include <QMap>
#include <QString>
#include <iostream>

/**
 * @class rollback
 * @brief Implements a deadlock recovery algorithm by rolling back processes to a previous state.
 *
 * The `rollback` class is a specific implementation of the `DeadlockRecoveryAlgorithm` interface.
 * It provides functionality to detect and resolve deadlocks in a system by rolling back processes
 * to a previously known good state. This class utilizes a rollback mechanism to recover from
 * deadlocks by reverting processes to their earlier state to free up resources and resolve
 * contention.
 *
 * The class overrides two main functions from the `DeadlockRecoveryAlgorithm`:
 * - `resolveDeadlock()`: Resolves the detected deadlock by rolling back processes.
 * - `startAlgorithm()`: Initiates the deadlock detection and recovery process.
 *
 * This class is designed to work with a list of processes and resources, along with a debug logger
 * to facilitate monitoring and debugging of the deadlock recovery process.
 */
class rollback: public DeadlockRecoveryAlgorithm
{
public:

    /**
     * @brief Constructs a new rollback algorithm instance.
     *
     * @param processes A list of processes involved in the deadlock recovery.
     * @param resources A list of resources involved in the deadlock recovery.
     * @param logger A pointer to a DebugLogger instance for logging purposes.
     */
    rollback(const QList<Process*>& processes, const QList<Resource*>& resources, DebugLogger* logger);

    /**
     * @brief Rolls back a process to a previous state.
     *
     * @param process The process to roll back.
     * @param rollbackPoint The state to roll back to.
     */
    void rollbackProcess(Process* process, int rollbackPoint);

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

};

#endif // ROLLBACKALGORITHM_H
