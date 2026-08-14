#include "debuglogger.h"

DebugLogger::DebugLogger(QPlainTextEdit* textEdit, QObject *parent)
    : QObject(parent), textObject(textEdit) {}

void DebugLogger::log(const QString &message) {
    if (textObject) {
        QMetaObject::invokeMethod(textObject, "appendPlainText", Qt::QueuedConnection, Q_ARG(QString, message));
    }
}
