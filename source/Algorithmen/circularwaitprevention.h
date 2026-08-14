#ifndef CIRCULARWAITPREVENTION_H
#define CIRCULARWAITPREVENTION_H

#include "Objects/debuglogger.h"
#include "DeadlockPreventionAlgorithmBase.h"
#include <QMutex>
#include <QMutexLocker>
/**
 * @class CircularWaitPrevention
 * @brief Implements the Circular Wait prevention strategy to avoid deadlock.
 *
 * The `CircularWaitPrevention` class ensures that processes acquire resources in a
 * predefined order to prevent circular wait conditions that could lead to a deadlock.
 * It overrides the base class's `executeAlgorithm()` method to enforce this strategy.
 */
class CircularWaitPrevention : public DeadlockPreventionAlgorithmBase {
public:
    /**
     * @brief Constructs the Circular Wait Prevention algorithm with a given list of processes and resources.
     * @param processes A list of pointers to processes that the algorithm manages.
     * @param resources A list of pointers to resources that the algorithm manages.
     * @param logger A pointer to a DebugLogger object for logging debug information.
     */
    CircularWaitPrevention(const QList<Process*>& processes, const QList<Resource*>& resources, DebugLogger* logger);

    /**
     * @brief Executes the Circular Wait prevention algorithm.
     * @return True if the algorithm successfully prevents deadlock; otherwise, false.
     */
    bool startAlgorithm() override;

    /**
     * @brief Initializes resources and processes with predefined settings.
     */
    void initializeResourcesAndProcesses();

    /**
     * @brief Assigns resources to a process in the correct order.
     * @param process The process to which resources are to be assigned.
     * @param resources The list of resources to consider for assignment.
     * @return True if all resources are assigned in order; otherwise, false.
     */
    bool assignResourceInOrder(Process* process, const QList<Resource*>& resources);
private:
    QMutex resourceMutex; /**< Lock for resource access */
};

#endif // CIRCULARWAITPREVENTION_H
