#ifndef ABORTALGORITHM_H
#define ABORTALGORITHM_H
#include "DeadlockRecoveryAlgorithm.h"

#include <QMutex>
#include <QMutexLocker>
#include <QList>
#include <QMap>
#include <QString>
#include <iostream>

/**
 * @class AbortAlgorithm
 * @brief A class that implements a deadlock recovery algorithm by aborting processes.
 *
 * The AbortAlgorithm class is derived from the DeadlockRecoveryAlgorithm base class
 * and provides an implementation of a deadlock recovery algorithm that resolves
 * deadlocks by aborting processes. This class provides functions to abort individual
 * processes, abort all deadlocked processes, resolve deadlocks, and start the
 * deadlock detection and recovery algorithm.
 *
 * The class uses the Qt framework for handling lists and strings, and a mutex
 * mechanism for thread safety.
 */

class AbortAlgorithm: public DeadlockRecoveryAlgorithm
{
public:
    /**
     * @brief Constructor for the AbortAlgorithm class.
     *
     * Initializes the algorithm with a list of processes and resources,
     * and a debug logger for logging purposes.
     *
     * @param processes A list of pointers to the processes involved in the deadlock.
     * @param resources A list of pointers to the resources involved in the deadlock.
     * @param logger A pointer to a DebugLogger object for logging debug information.
     */
    AbortAlgorithm(const QList<Process*>& processes, const QList<Resource*>& resources, DebugLogger* logger);

    /**
     * @brief Aborts a process and releases all resources allocated by it.
     *
     * This function forcibly terminates a process that is contributing to a deadlock
     * situation and releases any resources that were allocated by the aborted process.
     *
     * @param process The process to abort.
     */
    void abortProcess(Process* process);

    /**
     * @brief Aborts all processes that are in a deadlock state.
     *
     * This function iterates over a list of processes that are determined to be in
     * a deadlock state and aborts each one, releasing their allocated resources.
     *
     * @param processes List of processes to abort.
     */
    void abortAllDeadlockedProcesses(QList<Process*>& processes);

    /**
     * @brief Resolves a detected deadlock by aborting processes.
     *
     * Overrides the pure virtual function from the base class to provide a specific
     * implementation for resolving deadlocks by aborting processes.
     */
    void resolveDeadlock() override;

    /**
     * @brief Starts the deadlock detection and recovery algorithm.
     *
     * This function initiates the deadlock detection and recovery process.
     * It overrides the pure virtual function from the base class to provide a
     * specific implementation for starting the deadlock recovery algorithm.
     *
     * @return True if the deadlock was resolved successfully, otherwise false.
     */
    bool startAlgorithm() override;
};

#endif // ABORTALGORITHM_H
