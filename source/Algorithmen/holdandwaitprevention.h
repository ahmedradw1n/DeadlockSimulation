#ifndef HOLDANDWAITPREVENTION_H
#define HOLDANDWAITPREVENTION_H

#include "Objects/debuglogger.h"
#include "DeadlockPreventionAlgorithmBase.h"
#include <QMutex>
#include <QMutexLocker>
/**
 * @class HoldAndWaitPrevention
 * @brief Implements the Hold and Wait prevention strategy to avoid deadlock.
 *
 * The `HoldAndWaitPrevention` class prevents deadlock by ensuring that processes must
 * release all held resources before requesting new ones. It overrides the base class's
 * `executeAlgorithm()` method to enforce this strategy.
 */
class HoldAndWaitPrevention : public DeadlockPreventionAlgorithmBase {
public:
    /**
     * @brief Constructs the Hold and Wait Prevention algorithm with a given list of processes and resources.
     * @param processes A list of pointers to processes that the algorithm manages.
     * @param resources A list of pointers to resources that the algorithm manages.
     * @param logger A pointer to a DebugLogger object for logging debug information.
     */
    HoldAndWaitPrevention(const QList<Process*>& processes, const QList<Resource*>& resources, DebugLogger* logger);

    /**
     * @brief Executes the Hold and Wait prevention algorithm.
     * @return True if the algorithm successfully prevents deadlock; otherwise, false.
     */
    bool startAlgorithm() override;

    /**
     * @brief Sets up resources and processes with predefined settings to ensure no deadlock.
     */
    void setupResourcesAndProcesses();
private:
    QMutex resourceMutex; /**< Lock for resource access */
};

#endif // HOLDANDWAITPREVENTION_H
