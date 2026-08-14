#include "simulator.h"

Simulator::Simulator(QList<Process*> processes, QList<Resource*> resources, int algorithmIndex, DebugLogger* logger)
    : processes(processes), resources(resources), algorithmIndex(algorithmIndex), logger(logger) {
    setupEvents();
}


void Simulator::setupEvents() {
    switch (algorithmIndex) {
    case 1: {
        DeadlockRecoveryAlgorithm* algorithm = new interruption(processes, resources, logger);
        eventQueue.AddEvent(new Event([this, algorithm]() {
            bool result = algorithm->startAlgorithm();
            if (result) {
                logger->log("Interruption executed successfully.");
            } else {
                logger->log("Interruption failed.");
            }
        }, 1));
        break;

    }

    case 2: {
        DeadlockRecoveryAlgorithm* algorithm = new rollback(processes, resources, logger);
        eventQueue.AddEvent(new Event([this, algorithm]() {
            bool result = algorithm->startAlgorithm();
            if (result) {
                logger->log("Rollback executed successfully.");
            } else {
                logger->log("Rollback failed.");
            }
        },1));
        break;

    }

    case 3: {
        DeadlockRecoveryAlgorithm* algorithm = new AbortAlgorithm(processes, resources, logger);
        eventQueue.AddEvent(new Event([this, algorithm]() {
            bool result = algorithm->startAlgorithm();
            if (result) {
                logger->log("AbortAlgorithm executed successfully.");
            } else {
                logger->log("AbortAlgorithm failed.");
            }
        }, 1));
        break;

    }

    case 4: {
        BankersAlgorithm* banker = new BankersAlgorithm(processes, resources, logger);
        eventQueue.AddEvent(new Event([this, banker]() {
            if (banker->isSafeState()) {
                banker->processRequestsUntilComplete();
                logger->log("BankersAlgorithm processed all requests successfully.");
            } else {
                logger->log("The system is not in a safe state.");
            }
        }, 1));
        break;

    }

    case 5: {
        HoldAndWaitPrevention* holdAndWaitPrevention = new HoldAndWaitPrevention(processes, resources, logger);
        eventQueue.AddEvent(new Event([this, holdAndWaitPrevention]() {
            bool result = holdAndWaitPrevention->startAlgorithm();
            if (result) {
                logger->log("HoldAndWaitPrevention executed successfully.");
            } else {
                logger->log("HoldAndWaitPrevention failed.");
            }
        }, 1));
        break;
    }
    case 6: {
        NoPreemptionPrevention* algorithm = new NoPreemptionPrevention(processes, resources, logger);
        eventQueue.AddEvent(new Event([this, algorithm]() {
            bool result = algorithm->startAlgorithm();
            if (result) {
                logger->log("NoPreemptionPrevention executed successfully.");
            } else {
                logger->log("NoPreemptionPrevention failed.");
            }
        }, 1));
        break;
    }
    case 7: {
        CircularWaitPrevention* algorithm = new CircularWaitPrevention(processes, resources, logger);
        eventQueue.AddEvent(new Event([this, algorithm]() {
            bool result = algorithm->startAlgorithm();
            if (result) {
                logger->log("CircularWaitPrevention executed successfully.");
            } else {
                logger->log("CircularWaitPrevention failed.");
            }
        }, 1));
        break;
    }

    default:
        logger->log("Invalid choice. Please enter a number between 1 and 7.");
        break;
    }
}

void Simulator::runSimulation() {
    while (!eventQueue.isPaused() && eventQueue.getSize() > 0) {
        eventQueue.step();
        std::this_thread::sleep_for(std::chrono::milliseconds(500)); // The time paused after each step.
    }
}
