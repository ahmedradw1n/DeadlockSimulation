#ifndef SIMULATORWORKER_H
#define SIMULATORWORKER_H

#include <QObject>
#include "simulator.h"
#include "debuglogger.h"

/**
 * @class SimulatorWorker
 * @brief The SimulatorWorker class is responsible for managing and executing simulations.
 *
 * This class encapsulates the functionality to run a simulation using a Simulator instance. It runs the
 * simulation in a separate thread, allowing for asynchronous execution and monitoring.
 *
 * The SimulatorWorker class inherits from QObject, enabling it to use Qt's signal and slot mechanism to communicate
 * with other components.
 */
class SimulatorWorker : public QObject {
    Q_OBJECT

public:
    /**
     * @brief Constructs a new SimulatorWorker object.
     *
     * Initializes the simulator with the provided processes, resources, algorithm index, and logger.
     *
     * @param processes A list of pointers to the processes to be simulated.
     * @param resources A list of pointers to the resources required by the simulation.
     * @param algorithmIndex An integer representing the index of the algorithm to be used in the simulation.
     * @param logger A pointer to a DebugLogger object for logging simulation activities.
     * @param parent The parent QObject (optional).
     */
    SimulatorWorker(QList<Process*> processes, QList<Resource*> resources, int algorithmIndex, DebugLogger* logger, QObject *parent = nullptr)
        : QObject(parent), simulator(processes, resources, algorithmIndex, logger) {}

public slots:
    /**
     * @brief Starts the simulation.
     *
     * This slot is intended to be connected to a signal that triggers the start of the simulation.
     * It runs the simulation using the Simulator instance and emits a signal when the simulation finishes.
     */
    void runSimulation() {
        simulator.runSimulation();
        emit simulationFinished(simulator.isFinished());
    }

signals:
    /**
     * @brief Signal emitted when the simulation is finished.
     *
     * @param isFinished A boolean indicating whether the simulation finished successfully.
     */
    void simulationFinished(bool isFinished);

private:
    Simulator simulator; /**< The Simulator instance responsible for running the simulation. */
};

#endif // SIMULATORWORKER_H
