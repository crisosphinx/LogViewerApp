#pragma once

#include <QDateTime>

/**
 * Enumerator for logging level.
 */
enum class LogLevel {
    None,
    Unknown,
    Debug,
    Info,
    Warning,
    Error,
    Fatal
};

/**
 * Structure created for log entries.
 */
struct LogEntry {
    LogLevel    level     = LogLevel::Unknown;
    QDateTime   timestamp;
    QString     message;
    QString     raw;

    // Force return a boolean
    [[nodiscard]] bool isStructured() const { return level != LogLevel::Unknown; }
};
