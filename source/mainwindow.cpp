// mainwindow.cpp
#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::checkSimulationStatus);
        logger = new DebugLogger(ui->textEditDebug, this);
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_spinBoxCD_valueChanged(int arg1)
{
    cdCount = arg1;
}

void MainWindow::on_spinBoxPrinter_valueChanged(int arg1)
{
    printerCount = arg1;
}

void MainWindow::on_spinBoxPlotter_valueChanged(int arg1)
{
    plotterCount = arg1;
}


void MainWindow::on_pushButton_clicked()
{
    ui->textEditDebug->clear();
    int reId = 1;
    resources.clear();
    processes.clear();

    for (int i = 0; i < printerCount; i++) {
        resources.append(new Resource(reId, Resource::Printer));
        reId++;
    }
    for (int i = 0; i < cdCount; i++) {
        resources.append(new Resource(reId, Resource::CD));
        reId++;
    }
    for (int i = 0; i < plotterCount; i++) {
        resources.append(new Resource(reId, Resource::Plotter));
        reId++;
    }

    processes.append(new Process(1, 1));
    processes.append(new Process(2, 2));
    processes.append(new Process(3, 1));

    // Setup and start the simulation in a separate thread
    QThread *thread = new QThread;
    SimulatorWorker *worker = new SimulatorWorker(processes, resources, algorithmIndex, logger);

    worker->moveToThread(thread);
    connect(thread, &QThread::started, worker, &SimulatorWorker::runSimulation);
    connect(worker, &SimulatorWorker::simulationFinished, this, &MainWindow::handleSimulationFinished);
    connect(worker, &SimulatorWorker::simulationFinished, thread, &QThread::quit);
    connect(worker, &SimulatorWorker::simulationFinished, worker, &SimulatorWorker::deleteLater);
    connect(thread, &QThread::finished, thread, &QThread::deleteLater);

    operationTimer.start();  // Start measuring time
    thread->start();
    timer->start(1000);  // Start timer to check simulation status every second
}

void MainWindow::handleSimulationFinished(bool isFinished)
{
    timer->stop();  // Stop the timer when simulation is finished
    operationDuration = operationTimer.elapsed();  // Get elapsed time

    if (isFinished) {
        logger->log(QString("Simulation completed in %1 ms.").arg(operationDuration));
    } else {
        logger->log("Simulation still running.");
    }

    // Update UI with operation time
    ui->labelOperationTime->setText(QString::number(operationDuration) + " ms");
}

void MainWindow::checkSimulationStatus()
{
    // This function will be called periodically by the timer
    logger->log("Checking simulation status...");
}

void MainWindow::on_comboBox_currentIndexChanged(int index)
{
    algorithmIndex = index;

}

