#ifndef DEADLOCKPREVENTIONALGORITHMBASE_H
#define DEADLOCKPREVENTIONALGORITHMBASE_H

#include <QMutex>
#include <QList>
#include <QMap>
#include <QDebug>
#include <QString>
#include "Objects/process.h"
#include "Objects/resource.h"
#include "Objects/debuglogger.h"

class Process;
class Resource;

/**
 * @class DeadlockPreventionAlgorithmBase
 * @brief Base class for implementing various deadlock prevention algorithms.
 *
 * This class provides a framework for implementing deadlock prevention algorithms
 * by managing processes and resources, ensuring safe resource allocation, and
 * maintaining the order of resource requests. Derived classes must implement the
 * pure virtual function `executeAlgorithm()` which defines the specific deadlock
 * prevention strategy.
 */
class DeadlockPreventionAlgorithmBase {
public:
    QList<Process*> processes; ///< List of processes managed by the algorithm.
    QList<Resource*> resources; ///< List of resources managed by the algorithm.
    QMap<int, int> resourceOrder; ///< Mapping to ensure the correct order of resource requests.
    QMutex resourceMutex; /**< Lock for resource access */
    DebugLogger* logger; /**< Pointer to the DebugLogger for logging messages */
    /**
     * @brief Constructs the base deadlock prevention algorithm with a given list of processes and resources.
     * @param processes A list of pointers to processes that the algorithm manages.
     * @param resources A list of pointers to resources that the algorithm manages.
     * @param logger A pointer to a DebugLogger object for logging debug information.
     */
    DeadlockPreventionAlgorithmBase(const QList<Process*>& processes, const QList<Resource*>& resources, DebugLogger* logger);

    /**
     * @brief Virtual destructor for proper cleanup in derived classes.
     */
    virtual ~DeadlockPreventionAlgorithmBase() {}

    /**
     * @brief Initializes the resource order mapping to maintain safe allocation order.
     */
    void initializeResourceOrder();

    /**
     * @brief Checks if a process's request for a resource follows the established order.
     * @param process The process making the request.
     * @param resource The resource requested.
     * @return True if the request is in order; otherwise, false.
     */
    bool isRequestInOrder(Process* process, Resource* resource);

    /**
     * @brief Prints debug information about the resources allocated and requested by a process.
     * @param process The process to debug.
     */
    void debugProcessResources(Process* process);

    /**
     * @brief Pure virtual function to execute the specific deadlock prevention algorithm.
     * @return True if the algorithm successfully prevents deadlock; otherwise, false.
     */
    virtual bool startAlgorithm() = 0;
};

#endif // DEADLOCKPREVENTIONALGORITHMBASE_H
