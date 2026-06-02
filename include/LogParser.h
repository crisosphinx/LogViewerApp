#pragma once

#include "LogEntry.h"

class LogParser {
public:
    // Attempts structured parse first, falls back to plain text
    static LogEntry parse(const QString& line);

private:
    static LogEntry tryStructured(const QString& line);
    static LogLevel levelFromString(const QString& token);
};
