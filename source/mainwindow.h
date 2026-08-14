// mainwindow.h
#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QPlainTextEdit>
#include <QMainWindow>
#include <QElapsedTimer>
#include <QMainWindow>
#include <QSpinBox>
#include <QPushButton>
#include <QComboBox>

#include <QStackedWidget>
#include "Objects/resource.h"
#include "Objects/process.h"
#include "Algorithmen/bankersalgorithm.h"
#include "Algorithmen/DeadlockRecoveryAlgorithm.h"
#include "Algorithmen/DeadlockPreventionAlgorithmBase.h"
#include "Algorithmen/circularwaitprevention.h"
#include "Algorithmen/holdandwaitprevention.h"
#include "Algorithmen/nopreemptionprevention.h"
#include "Objects/simulator.h"
#include "Objects/simulatorworker.h"
#include <QThread>
#include <QTimer>
#include "Objects/debuglogger.h"
QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_spinBoxCD_valueChanged(int arg1);
    void on_spinBoxPrinter_valueChanged(int arg1);
    void on_spinBoxPlotter_valueChanged(int arg1);
    void on_pushButton_clicked();
    void handleSimulationFinished(bool isFinished);
    void checkSimulationStatus();  // Make it private to ensure it's used only internally

    void on_comboBox_currentIndexChanged(int index);

private:
    Ui::MainWindow *ui;
    QTimer *timer;
    QElapsedTimer operationTimer;  // Timer to measure operation time
    qint64 operationDuration;  // Variable to store operation time
    DebugLogger* logger; /**< Pointer to DebugLogger */
    int cdCount = 0, printerCount = 0, plotterCount = 0, algorithmIndex = 0;
    QList<Process*> processes;
    QList<Resource*> resources;
};

#endif // MAINWINDOW_H
