#include "bankersalgorithm.h"
#include <QDebug>
#include <QRandomGenerator>

// Constructor initializes the process and resource lists and sets up initial states
BankersAlgorithm::BankersAlgorithm(const QList<Process*>& processes, const QList<Resource*>& resources, DebugLogger* logger)
    : processes(processes), resources(resources), logger(logger) {
    initializeResourcesForProcesses();
    initializeMatrices();
}

// Initializes the resources for each process with random total units and allocations
void BankersAlgorithm::initializeResourcesForProcesses() {
    QRandomGenerator* randomGen = QRandomGenerator::global();  // Random number generator for setting resource units

    // Set total number of units for each resource to a random value between 5 and 15
    QList<int> totalUnits;
    for (int i = 0; i < resources.size(); ++i) {
        int total = randomGen->bounded(5, 15);  // Generate a random total number of units
        totalUnits.append(total);
        resources[i]->setTotalUnits(total);  // Set total units for the resource
        resources[i]->setAvailableUnits(total); // Initial available units are set to total units
    }

    // Initialize the maximum and allocated resources for each process
    for (int i = 0; i < processes.size(); ++i) {
        Process* process = processes[i];
        QMap<Resource*, int> maxResources;
        QMap<Resource*, int> allocatedResources;

        for (int j = 0; j < resources.size(); ++j) {
            Resource* resource = resources[j];

            // Determine maximum requirement randomly up to the total number of the resource
            int maxResourceUnits = randomGen->bounded(1, resources[j]->getTotalUnits());
            maxResources[resource] = maxResourceUnits;

            // Determine allocated units randomly up to the maximum requirement
            int allocatedUnits = randomGen->bounded(0, maxResourceUnits);
            allocatedResources[resource] = allocatedUnits;

            // Update available resources in the system
            resources[j]->setAvailableUnits(resources[j]->getAvailableUnits() - allocatedUnits);
        }

        // Set the resource requirements and allocated resources for the process
        process->setMaxResources(maxResources);
        for (auto it = allocatedResources.begin(); it != allocatedResources.end(); ++it) {
            process->requestResource(it.key(), it.value());
        }
    }

    // Update available resources after initial allocation
    available.resize(resources.size());
    for (int i = 0; i < resources.size(); ++i) {
        available[i] = resources[i]->getAvailableUnits();
    }
}

// Initialize matrices for allocation and resource needs
void BankersAlgorithm::initializeMatrices() {
    allocationMatrix.resize(processes.size());
    needMatrix.resize(processes.size());

    QVector<int> totalUnits(resources.size(), 0);
    QVector<int> allocatedUnits(resources.size(), 0);

    // Calculate total units per resource
    for (int j = 0; j < resources.size(); ++j) {
        totalUnits[j] = resources[j]->getTotalUnits();
    }

    // Initialize allocation and need matrices for each process
    for (int i = 0; i < processes.size(); ++i) {
        allocationMatrix[i].resize(resources.size());
        needMatrix[i].resize(resources.size());

        Process* process = processes[i];

        for (int j = 0; j < resources.size(); ++j) {
            Resource* resource = resources[j];
            int maxUnits = process->getMaxResources().value(resource, 0);
            int allocated = process->getAllocatedResources().value(resource, 0);

            // Ensure allocated units do not exceed total units available
            if (allocated > totalUnits[j]) {
                allocated = totalUnits[j];
            }

            allocationMatrix[i][j] = allocated;
            needMatrix[i][j] = maxUnits - allocated;
            allocatedUnits[j] += allocated;

            // Update resource allocation if resources are allocated
            if (allocated > 0) {
                resource->allocate(allocated);
            }
        }
    }

    // Calculate the available units based on initial allocations
    available.resize(resources.size());
    for (int j = 0; j < resources.size(); ++j) {
        available[j] = totalUnits[j] - allocatedUnits[j];
    }
}

// Check if the system is in a safe state
bool BankersAlgorithm::isSafeState() {
    QVector<bool> finished(processes.size(), false);
    QVector<int> work = available;

    while (true) {
        bool found = false;

        // Try to find a process that can finish with the current available resources
        for (int i = 0; i < processes.size(); ++i) {
            if (!finished[i] && canProcessFinish(i)) {
                // Process can finish, update work vector
                for (int j = 0; j < resources.size(); ++j) {
                    work[j] += allocationMatrix[i][j];
                }
                finished[i] = true;
                found = true;
            }
        }

        // If no process could be found that can finish, break loop
        if (!found) {
            // If all processes are finished, system is in safe state
            return std::all_of(finished.begin(), finished.end(), [](bool state) { return state; });
        }
    }
}

// Update the matrices for resource allocation and needs
void BankersAlgorithm::updateMatrices() {
    QMutexLocker locker(&matrixMutex);    // Lock for secure access to matrices
    // Reset available resources to total units
    for (int j = 0; j < resources.size(); ++j) {
        available[j] = resources[j]->getTotalUnits();
    }

    // Recalculate the allocation and need matrices for each process
    for (int i = 0; i < processes.size(); ++i) {
        for (int j = 0; j < resources.size(); ++j) {
            Resource* resource = resources[j];
            int allocated = processes[i]->getAllocatedResources().value(resource, 0);
            int maxUnits = processes[i]->getMaxResources().value(resource, 0);

            allocationMatrix[i][j] = allocated;
            needMatrix[i][j] = maxUnits - allocated;

            // Subtract allocated units from available resources
            available[j] -= allocated;
        }
    }

    logger->log("Updated Matrices:");
    printStatus(); // Print updated matrices for debugging

    if (isSafeState()) {
        logger->log("The system is in a safe state.");
    } else {
        logger->log("The system is not in a safe state.");
    }
}


// Check if a given process can finish with current available resources
bool BankersAlgorithm::canProcessFinish(int processIndex) const {
    for (int j = 0; j < resources.size(); ++j) {
        if (needMatrix[processIndex][j] > available[j]) {
            return false;  // Process cannot finish if it needs more resources than available
        }
    }
    return true;  // Process can finish
}

// Print the current state of the system matrices and available resources
void BankersAlgorithm::printStatus() const {
    int numProcesses = allocationMatrix.size(); // Number of rows
    int numResources = resources.size();        // Number of columns

    // Print headers for the matrices
    QString headerAllocation = "Allocation Matrix";
    QString headerNeed = "Need Matrix";
    QString headerFormat = headerAllocation.leftJustified(COLUMN_WIDTH * numResources + 5) + headerNeed;

    logger->log(headerFormat);

    // Print the column headers for resources
    QString columnHeaders;
    for (int j = 0; j < numResources; ++j) {
        columnHeaders += QString("").arg(j).rightJustified(COLUMN_WIDTH);
    }
    QString headers = columnHeaders + QString("   ") + columnHeaders;
    logger->log(headers);

    // Print rows of both matrices
    for (int i = 0; i < numProcesses; ++i) {
        QString allocationRow;
        QString needRow;

        for (int j = 0; j < numResources; ++j) {
            allocationRow += QString::number(allocationMatrix[i][j]).rightJustified(COLUMN_WIDTH);
            needRow += QString::number(needMatrix[i][j]).rightJustified(COLUMN_WIDTH);
        }

        // Combine rows from both matrices with a fixed spacing between them
        QString matrixRow = allocationRow + "               " + needRow;
        logger->log(matrixRow);
    }

    // Print available resources
    logger->log("Available Resources:");
    QString availableResources;
    for (int j = 0; j < numResources; ++j) {
        availableResources += QString::number(available[j]).rightJustified(COLUMN_WIDTH);
    }
    logger->log(availableResources);
}
// Continuously process requests until all processes are completed or no more can be finished
void BankersAlgorithm::processRequestsUntilComplete() {
    QMutexLocker locker(&resourceMutex); // Lock for resource access

    updateMatrices();
    logger->log("Initial System Status:");

    // Loop until all processes are completed or no more processes can finish
    bool processFinished = true;  // Set to true when a process finishes
    while (!processes.isEmpty() && processFinished) {
        processFinished = false;  // Assume no process can finish initially

        for (int i = processes.size() - 1; i >= 0; --i) {
            if (canProcessFinish(i)) {
                logger->log(QString("Process %1 can finish safely.").arg(processes[i]->getId()));

                // Release resources back to the system
                for (int j = 0; j < resources.size(); ++j) {
                    available[j] += allocationMatrix[i][j];
                }

                logger->log(QString("Allocating resources to Process %1:").arg(processes[i]->getId()));

                // Corrected portion: Convert QVector<int> to QString for logging
                QStringList availableResourcesStrList;
                for (int resource : available) {
                    availableResourcesStrList << QString::number(resource);
                }
                logger->log(QString("Available Resources: %1").arg(availableResourcesStrList.join(", ")));

                printStatus();

                logger->log(QString("Process %1 completed and removed from the list.").arg(processes[i]->getId()));

                processes[i]->releaseAllResources();  // Release all resources allocated to the process
                processes.removeAt(i);
                allocationMatrix.removeAt(i);
                needMatrix.removeAt(i);

                updateMatrices();  // Update the matrices after processing a request
                logger->log("System Status after updating matrices:");
                printStatus();

                processFinished = true;  // A process finished, continue outer loop
            }
        }
    }

    if (processes.isEmpty()) {
        logger->log("All processes completed.");
    } else {
        logger->log("Some processes could not be completed.");
    }
}
