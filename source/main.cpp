
#include <QCoreApplication>
#include <QList>
#include <QDebug>
#include "Objects/resource.h"
#include "Objects/process.h"
#include "Objects/simulator.h"
#include "Objects/event.h"
#include "Objects/eventqueue.h"
#include "mainwindow.h"
#include "Algorithmen/bankersalgorithm.h"
#include "Algorithmen/DeadlockRecoveryAlgorithm.h"
#include "Algorithmen/DeadlockPreventionAlgorithmBase.h"
#include "Algorithmen/circularwaitprevention.h"
#include "Algorithmen/holdandwaitprevention.h"
#include "Algorithmen/nopreemptionprevention.h"
#include <QApplication>


//mainwindow


int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // Erstelle das Hauptfenster
    MainWindow w;

    // Zeige das Hauptfenster an
    w.show();

    // Starte die Event-Schleife
    return a.exec();
}





 //Die Klassen direkt testen
   /*
int main(int argc, char *argv[]) {
    QCoreApplication a(argc, argv);

    // Erstellen von Ressourcen
    QList<Resource*> resources;
    resources.append(new Resource(1, Resource::Printer));
  resources.append(new Resource(2, Resource::CD));
   resources.append(new Resource(3, Resource::Plotter));
  resources.append(new Resource(4, Resource::Printer));
   resources.append(new Resource(5, Resource::Printer));

    // Erstellen von Prozessen
    QList<Process*> processes;
    processes.append(new Process(1, 1));
    processes.append(new Process(2, 2));
    processes.append(new Process(3, 1));



    NoPreemptionPrevention algorithm(processes, resources);

    // Execute the algorithm
    bool result = algorithm.executeAlgorithm();
    if (result) {
        qDebug() << "NoPreemptionPrevention  algorithm executed successfully.";
    } else {
        qDebug() << "NoPreemptionPrevention algorithm failed.";
    }

    if (algorithm.wasAnyProcessForced()) {
        qDebug() << "At least one process was forced to release resources.";
    } else {
        qDebug() << "No processes were forced to release resources.";
    }

    DeadlockRecoveryAlgorithm deadlockAlgorithm(processes, resources);

    // Step 4: Start the algorithm
    bool resolved = deadlockAlgorithm.startAlgorithm();

    // Step 5: Output the result
    if (resolved) {
        std::cout << "Deadlock resolved successfully!" << std::endl;
    } else {
        std::cout << "Deadlock could not be resolved." << std::endl;
    }


    // Bankers Algorithmus initialisieren
    BankersAlgorithm banker(processes, resources);
    if(banker.isSafeState()){
        banker.processRequestsUntilComplete();

    }else{
        qDebug() << "The system is not in a safe state.";
    }



    HoldAndWaitPrevention holdAndWaitPrevention(processes, resources);

    // Run the algorithm
    bool success = holdAndWaitPrevention.executeAlgorithm();

    // Output results
    if (success) {
        qDebug() << "All processes completed successfully without deadlock.";
    } else {
        qDebug() << "Some processes could not be completed due to insufficient resources.";
    }



    CircularWaitPrevention algorithm(processes, resources);

    // Execute the algorithm
    bool result = algorithm.executeAlgorithm();
    if (result) {
        qDebug() << "Circular Wait Prevention algorithm executed successfully.";
    } else {
        qDebug() << "Circular Wait Prevention algorithm failed.";
    }




    qDeleteAll(processes);
    qDeleteAll(resources);
    return a.exec();
}

*/








