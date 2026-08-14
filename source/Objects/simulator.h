#ifndef SIMULATOR_H
#define SIMULATOR_H

#include "eventqueue.h"
#include "Algorithmen/bankersalgorithm.h"
#include "Algorithmen/DeadlockRecoveryAlgorithm.h"
#include "Algorithmen/DeadlockPreventionAlgorithmBase.h"
#include "Algorithmen/circularwaitprevention.h"
#include "Algorithmen/holdandwaitprevention.h"
#include "Algorithmen/nopreemptionprevention.h"
#include "Algorithmen/abortalgorithm.h"
#include "Algorithmen/interruptionalgorithm.h"
#include "Algorithmen/rollbackalgorithm.h"
#include "debuglogger.h"
#include <QList>
#include <thread>
#include <chrono>

/**
 * @class Simulator
 * @brief Simulates the execution of processes and resources in a system using various deadlock algorithms.
 *
 * The Simulator class controls the flow of the simulation by processing events in an event queue (EventQueue).
 * The simulation can use different algorithms to avoid or handle deadlocks. The simulator allows
 * step-by-step execution and provides information about the completion of the simulation.
 */
class Simulator {
private:
    EventQueue eventQueue;           /**< Event queue for events during the simulation */
    QList<Process*> processes;       /**< List of processes to be simulated */
    QList<Resource*> resources;      /**< List of resources in the system */
    int algorithmIndex;              /**< Index of the selected deadlock algorithm */
    DebugLogger* logger;             /**< Pointer to DebugLogger for logging events */

    /**
     * @brief Initializes the events for the simulation.
     *
     * This method sets up the initial events in the event queue based on the provided
     * processes and resources.
     */
    void setupEvents();

public:
    /**
     * @brief Constructor for the Simulator class.
     * @param processes List of processes to be simulated
     * @param resources List of available resources in the system
     * @param algorithmIndex Index of the deadlock algorithm to be used
     * @param logger Pointer to a DebugLogger object for logging
     */
    Simulator(QList<Process*> processes, QList<Resource*> resources, int algorithmIndex, DebugLogger* logger);

    /**
     * @brief Runs the entire simulation.
     *
     * This method starts the simulation and processes all events in the queue until it is empty.
     */
    void runSimulation();

    /**
     * @brief Executes a single step of the simulation.
     *
     * This method processes the next event in the queue and advances the simulation by one step.
     */
    void stepSimulation() {
        eventQueue.step();
    }

    /**
     * @brief Checks if the simulation is finished.
     * @return true if the event queue is empty and the simulation is complete; false otherwise.
     */
    bool isFinished() {
        return eventQueue.getSize() == 0;
    }
};

#endif // SIMULATOR_H
