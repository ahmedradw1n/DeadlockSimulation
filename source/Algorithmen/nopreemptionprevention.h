#ifndef NOPREEMPTIONPREVENTION_H
#define NOPREEMPTIONPREVENTION_H

#include "Objects/debuglogger.h"
#include "DeadlockPreventionAlgorithmBase.h"
#include <QMutex>
#include <QMutexLocker>
/**
 * @class NoPreemptionPrevention
 * @brief Implements the No Preemption prevention strategy to avoid deadlock.
 *
 * The `NoPreemptionPrevention` class prevents deadlock by ensuring that resources
 * once allocated cannot be forcibly taken from a process. It overrides the base class's
 * `executeAlgorithm()` method to enforce this strategy and includes methods for
 * logging and managing forced releases.
 */
class NoPreemptionPrevention : public DeadlockPreventionAlgorithmBase {
public:

    /**
     * @brief Constructs the No Preemption Prevention algorithm with a given list of processes and resources.
     * @param processes A list of pointers to processes that the algorithm manages.
     * @param resources A list of pointers to resources that the algorithm manages.
     * @param logger A pointer to a DebugLogger object for logging debug information.
     */
    NoPreemptionPrevention(const QList<Process*>& processes, const QList<Resource*>& resources, DebugLogger* logger);

    /**
     * @brief Executes the No Preemption prevention algorithm.
     * @return True if the algorithm successfully prevents deadlock; otherwise, false.
     */
    bool startAlgorithm() override;

    /**
     * @brief Logs the forced release of resources from a process.
     * @param process The process from which resources were forcibly released.
     */
    void logForcedRelease(Process* process);

    /**
     * @brief Checks if any process was forced to release its resources.
     * @return True if any process was forced; otherwise, false.
     */
    bool wasAnyProcessForced() const;

private:
    /**
     * @brief Initializes resources with fixed units for the algorithm.
     */
    void initializeResources();
    /**
     * @brief Forces a process to release all its resources.
     * @param process The process from which to release resources.
     * @return True if all resources were successfully released; otherwise, false.
     */
    bool forceReleaseAllResources(Process* process);
    /**
     * @brief Forces a process to release a specific resource.
     * @param process The process from which to release the resource.
     * @param resource The resource to be released.
     * @return True if the resource was successfully released; otherwise, false.
     */
    bool forceReleaseResource(Process* process, Resource* resource);

    /**
     * @brief Checks if it is safe to forcefully preempt a resource from a process.
     * @param process The process being checked.
     * @param resource The resource being considered for preemption.
     * @return True if it is safe to preempt the resource; otherwise, false.
     *
     * This function evaluates the safety of preempting a resource from a given process.
     * It is used by the algorithm to ensure that any action taken does not lead to
     * an unstable or deadlocked state.
     */
    bool checkPreemptionSafety(Process* process, Resource* resource);

    QMutex resourceMutex; /**< Lock for resource access */
    bool anyProcessForced; /**< Indicates whether any process was forced to release its resources. */
};

#endif // NOPREEMPTIONPREVENTION_H
