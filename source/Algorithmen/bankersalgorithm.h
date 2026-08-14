#ifndef BANKERSALGORITHM_H
#define BANKERSALGORITHM_H

#include <QList>
#include <QMap>
#include <QVector>
#include "Objects/process.h"
#include "Objects/resource.h"
#include "Objects/debuglogger.h"
#include <mutex>
#include <QMutexLocker>
/**
 * @class BankersAlgorithm
 * @brief This class implements the Banker's Algorithm to manage resource allocation
 *        and ensure a safe state in a concurrent system.
 *
 * The Banker's Algorithm is used in operating systems to avoid deadlock conditions.
 * This class uses the algorithm to allocate resources to processes in such a way that
 * the system remains in a safe state, i.e., it avoids deadlock. It manages resources
 * and processes, checks system safety, updates resource allocation matrices, and
 * handles resource requests.
 */
class BankersAlgorithm {
public:
    /**
     * @brief Constructs a BankersAlgorithm object with the given processes and resources.
     * @param processes A list of pointers to processes that the algorithm manages.
     * @param resources A list of pointers to resources that the algorithm manages.
     * @param logger A pointer to a DebugLogger object for logging debug information.
     */
    BankersAlgorithm(const QList<Process*>& processes, const QList<Resource*>& resources, DebugLogger* logger);

    /**
     * @brief Checks if the system is in a safe state using the Banker's Algorithm.
     *
     * A safe state is one in which there exists a sequence of all processes
     * such that each process can obtain its maximum resources without causing
     * a deadlock.
     *
     * @return True if the system is in a safe state; otherwise, false.
     */
    bool isSafeState();

    /**
     * @brief Updates the allocation and need matrices based on current process states.
     *
     * This function recalculates the allocation and need matrices for each process
     * based on the resources they have been allocated and the remaining resources
     * they need to complete.
     */
    void updateMatrices();

    /**
     * @brief Checks if a process can finish with the currently available resources.
     * @param processIndex The index of the process to check.
     *
     * This function determines if a process can complete with the resources
     * currently available. It checks if the need of the process can be satisfied
     * with the available resources.
     *
     * @return True if the process can finish; otherwise, false.
     */
    bool canProcessFinish(int processIndex) const;

    /**
     * @brief Prints the current status of the system including allocation and need matrices,
     *        as well as available resources.
     *
     * This function outputs the current allocation matrix, need matrix, and the
     * available resources vector, which helps in understanding the current state
     * of resource allocation.
     */
    void printStatus() const;

    /**
     * @brief Initializes resources for each process and sets up the initial state of the resources.
     *
     * This function sets the initial number of resources available for each process
     * and prepares the system for resource allocation.
     */
    void initializeResourcesForProcesses();

    /**
     * @brief Initializes the allocation and need matrices for the Banker's Algorithm.
     *
     * This function sets up the initial allocation matrix and the need matrix,
     * which represent the number of resources allocated to each process and the
     * number of additional resources each process will need to complete, respectively.
     * It also calculates the initial available resources after allocation.
     */
    void initializeMatrices();

    /**
     * @brief Processes resource requests until all processes are completed or cannot proceed further.
     *
     * This function simulates the processing of resource requests from processes.
     * It continues to allocate resources to processes if the system remains in a safe
     * state and processes can complete their execution.
     */
    void processRequestsUntilComplete();

private:
    QList<Process*> processes; /**< A list of pointers to processes involved in the system. */
    QList<Resource*> resources; /**< A list of pointers to resources available in the system. */
    DebugLogger* logger; /**< Pointer to DebugLogger */
    QVector<QVector<int>> allocationMatrix; /**< Matrix indicating the number of each resource allocated to each process. */
    QVector<QVector<int>> needMatrix; /**< Matrix indicating the number of each resource that each process still needs. */
    QVector<int> available; /**< Vector indicating the number of available units for each resource. */
    std::mutex resourceMutex; /**< Lock for resource access */
    std::mutex matrixMutex;   /**< Lock for matrix access */
    const int COLUMN_WIDTH = 6;/**< Determines the width of colmus while printing. */
};

#endif // BANKERSALGORITHM_H
