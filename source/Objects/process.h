#ifndef PROCESS_H
#define PROCESS_H
#include <QRandomGenerator>
#include <QMap>
#include <QString>
#include "resource.h"
#include <QMutex>
#include <QWaitCondition>

/**
 * @class Process
 * @brief Represents a process in a resource management system.
 *
 * The `Process` class models a process that requests and releases resources.
 * It maintains information about the resources requested, allocated, and
 * the maximum resources it can request. The class supports operations to
 * manage resources, set rollback points, change priorities, and handle process states.
 *
 * @note This class is designed to work in a multithreaded environment.
 *
 * @see Resource
 */
class Process {
public:
    /**
     * @brief Constructs a new Process with a given ID, priority, and list of resources.
     * @param id The ID of the process.
     * @param priority The initial priority of the process.
     * @param resourceList The list of resources associated with the process.
     */
    Process(int id, int priority, const QList<Resource*>& resourceList);

    /**
     * @brief Constructs a new Process with a given ID and priority.
     * @param id The ID of the process.
     * @param priority The initial priority of the process.
     */
    Process(int id, int priority);

    /**
     * @enum ProcessState
     * @brief Represents the possible states of a process.
     */
    enum ProcessState { RUNNING, WAITING, TERMINATED,FINISHED };

    /**
     * @brief Gets the ID of the process.
     * @return The ID of the process as a QString.
     */
    QString getId() const;

    /**
     * @brief Requests a specific number of units of a resource.
     * @param resource The resource to request.
     * @param units The number of units requested.
     */
    void requestResource(Resource* resource, int units);

    /**
     * @brief Releases a specific number of units of a resource.
     * @param resource The resource to release.
     * @param units The number of units to release.
     */
    void releaseResource(Resource* resource, int units);

    /**
     * @brief Sets a rollback point for the process.
     * @param rollbackPoint The rollback point to be set.
     */
    void setRollbackPoint(int rollbackPoint);

    /**
     * @brief Rolls back the process to a previously set rollback point.
     * @param rollbackPoint The rollback point to roll back to.
     */
    void rollbackToPoint(int rollbackPoint);

    /**
     * @brief Gets the priority of the process.
     * @return The current priority of the process.
     */
    int getPriority() const;


    /**
     * @brief Sets the priority of the process.
     * @param priority The new priority to be set.
     */
    void setPriority(int priority);

    /**
     * @brief Gets the map of resources requested by the process.
     * @return A QMap containing the requested resources and their respective units.
     */
    QMap<Resource*, int> getRequestedResources() const;

    /**
     * @brief Gets the map of resources currently allocated to the process.
     * @return A QMap containing the allocated resources and their respective units.
     */
    QMap<Resource*, int> getAllocatedResources() const;

    /**
     * @brief Gets the map of maximum resources that can be requested by the process.
     * @return A QMap containing the maximum resources and their respective units.
     */
    QMap<Resource*, int> getMaxResources() const; // Neue Methode

    /**
     * @brief Sets the map of maximum resources that the process can request.
     * @param maxResources A QMap containing the maximum resources and their respective units.
     */
    void setMaxResources(const QMap<Resource*, int>& maxResources);

    /**
     * @brief Saves the original priority of the process.
     */
    void saveOriginalPriority();

    /**
     * @brief Restores the process's priority to its original value.
     */
    void restoreOriginalPriority();

    /**
     * @brief Gets the current rollback point.
     * @return The current rollback point of the process.
     */
    int getRollbackPoint() const;

    /**
     * @brief Releases all resources currently allocated to the process.
     */
    void releaseAllResources();

    /**
     * @brief Initializes the resources for the process from a list.
     * @param resourceList The list of resources to initialize.
     */
    void initializeResources(const QList<Resource*>& resourceList);

    /**
     * @brief Gets the current state of the process.
     * @return The current state of the process as a ProcessState.
     */
    ProcessState getState() const;

    /**
     * @brief Sets the state of the process.
     * @param newState The new state to set for the process.
     */
    void setState(ProcessState newState);

private:
    QMutex processMutex; ///< Mutex for synchronizing access to the process.
    QWaitCondition condition; ///< Condition variable for process synchronization.
    int id; ///< The unique identifier for the process.
    int priority; ///< The current priority of the process.
    int originalPriority; ///< The original priority of the process.
    ProcessState state; ///< The current state of the process.
    QList<Resource*> resourceRequestOrder; ///< The order in which resources are requested.
    QMap<Resource*, int> requestedResources; ///< The resources requested by the process.
    QMap<Resource*, int> allocatedResources; ///< The resources allocated to the process.
    QMap<Resource*, int> maxResources; ///< The maximum resources that can be requested.
    int rollbackPoint; ///< The current rollback point for the process.
    QList<QMap<Resource*, int>> rollbackHistory; ///< History of rollback points for the process.
};

#endif // PROCESS_H
