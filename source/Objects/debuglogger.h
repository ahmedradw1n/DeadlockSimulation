#ifndef DEBUGLOGGER_H
#define DEBUGLOGGER_H

#include <QObject>
#include <QPlainTextEdit>

/**
 * @class DebugLogger
 * @brief The DebugLogger class provides a simple logging mechanism that outputs messages to a QPlainTextEdit widget.
 *
 * This class is derived from QObject and provides a slot to log messages.
 * The messages are appended to a QPlainTextEdit widget in a thread-safe manner using Qt's queued connections.
 */
class DebugLogger : public QObject {
    Q_OBJECT

public:
    /**
     * @brief Constructs a DebugLogger object.
     *
     * Initializes the DebugLogger with a given QPlainTextEdit pointer to display log messages.
     *
     * @param textEdit A pointer to a QPlainTextEdit where log messages will be displayed.
     * @param parent The parent object of this instance (default is nullptr).
     */
    explicit DebugLogger(QPlainTextEdit* textEdit, QObject *parent = nullptr);

public slots:
    /**
     * @brief Logs a message to the associated QPlainTextEdit.
     *
     * This slot appends the given message to the QPlainTextEdit widget in a thread-safe way.
     *
     * @param message The message to log.
     */
    void log(const QString &message);

private:
    QPlainTextEdit* textObject; /**< Pointer to the QPlainTextEdit where messages are displayed. */
};

#endif // DEBUGLOGGER_H
