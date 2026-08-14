#ifndef DEADLOCKRECOVERYALGORITHM_H
#define DEADLOCKRECOVERYALGORITHM_H

#include "Objects/process.h"
#include "Objects/debuglogger.h"

#include "Objects/resource.h"
#include <QMutex>
#include <QMutexLocker>
#include <QList>
#include <QMap>
#include <QString>
#include <iostream>
/**
 * @class DeadlockRecoveryAlgorithm
 *
 * @brief This class provides a mechanism for detecting and recovering from deadlocks in a system with multiple processes and resources.
 *
 * The DeadlockRecoveryAlgorithm class is designed to handle scenarios where multiple processes compete for a limited set of resources,
 * potentially leading to a deadlock—a situation where two or more processes are unable to proceed because each is waiting for the other to release a resource.
 * This class provides methods to simulate a deadlock scenario, detect deadlocks, and recover from them using various strategies such as rolling back, interrupting, or aborting processes.
 *
 * @note The class assumes that there are at least two processes and two resources to properly simulate and handle a deadlock.
 */

class DeadlockRecoveryAlgorithm {
public:
    QList<Process*> processes;  ///< List of processes involved in deadlock detection and recovery
    QList<Resource*> resources; ///< List of resources involved in deadlock detection and recovery
    QMutex mutex;               ///< Mutex to ensure thread safety during deadlock detection and resolution

    /**
     * @brief Constructor to initialize the DeadlockRecoveryAlgorithm with processes and resources.
     *
     * @param processes A list of pointers to processes that the algorithm manages.
     * @param resources A list of pointers to resources that the algorithm manages.
     * @param logger A pointer to a DebugLogger object for logging debug information.
     */
    DeadlockRecoveryAlgorithm(const QList<Process*>& processes, const QList<Resource*>& resources, DebugLogger* logger);

    /**
     * @brief Initializes resources with a fixed number of units and sets up processes to create a deadlock scenario.
     */
    void initializeResourcesAndProcesses();

    /**
     * @brief Creates a deadlock scenario with the given processes and resources.
     *
     * Assumes there are at least two processes and two resources.
     */
    void createDeadlockScenario();


    /**
     * @brief Detects if there is a deadlock in the system.
     *
     * @return True if a deadlock is detected, otherwise false.
     */
    bool detectDeadlock();

    /**
     * @brief Pure virtual function to start the deadlock detection and recovery algorithm.
     *
     * @return True if the deadlock was resolved, otherwise false.
     */
    virtual bool startAlgorithm() = 0;

    /**
     * @brief Pure virtual function to resolve the detected deadlock.
     */
    virtual void resolveDeadlock() = 0;

    /**
     * @brief Checks if a process is in a deadlock state.
     *
     * @param process The process to check.
     * @return True if the process is in a deadlock, otherwise false.
     */
    bool isProcessInDeadlock(Process* process);



    /**
     * @brief Finds the process that owns a given resource.
     *
     * @param resource The resource to check.
     * @return The process owning the resource, or nullptr if no process owns it.
     */
    Process* findProcessOwningResource(Resource* resource);

    /**
     * @brief Performs a depth-first search to detect cycles in the resource allocation graph.
     *
     * @param process The process to start the search from.
     * @param processState State of each process during the search.
     * @param resourceState State of each resource during the search.
     * @return True if a cycle is detected, otherwise false.
     */
    bool dfsDetectCycle(Process* process, QMap<Process*, int>& processState, QMap<Resource*, int>& resourceState);

    /**
     * @brief Checks if there is a cycle in the resource allocation graph.
     *
     * @param processes List of processes to check.
     * @param resources List of resources to check.
     * @return True if a cycle is detected, otherwise false.
     */
    bool isCycleDetected(const QList<Process*>& processes, const QList<Resource*>& resources);



    /**
     * @brief Logs an action taken during the deadlock detection and recovery process.
     *
     * @param action The action to log.
     */
    void logAction(const QString& action);

private:
    QList<QString> actionLog;  ///< List to store the logs of actions taken*/
    QMutex resourceMutex; /**< Lock for resource access */
    DebugLogger* logger; ///< Pointer to a DebugLogger instance*/
};

#endif // DEADLOCKRECOVERYALGORITHM_H
