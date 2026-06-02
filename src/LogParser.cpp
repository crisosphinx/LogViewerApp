#include "LogParser.h"
#include <QRegularExpression>

// Matches: [LEVEL] HH:mm:ss - message
//      or: [LEVEL] yyyy-MM-dd HH:mm:ss - message
static const QRegularExpression kStructuredRx(
    R"(^\[(\w+)\]\s+([\d\-]+ )?(\d{2}:\d{2}:\d{2})\s*[-|]\s*(.+)$)"
);

LogEntry LogParser::parse(const QString& line) {
    if (line.trimmed().isEmpty())
        return {};

    LogEntry entry = tryStructured(line);
    if (entry.isStructured())
        return entry;

    // Plain text fallback
    entry.level   = LogLevel::Unknown;
    entry.message = line;
    entry.raw     = line;
    return entry;
}

LogEntry LogParser::tryStructured(const QString& line) {
    const QRegularExpressionMatch match = kStructuredRx.match(line);
    if (!match.hasMatch())
        return {};

    LogEntry entry;
    entry.raw     = line;
    entry.level   = levelFromString(match.captured(1).toUpper());
    entry.message = match.captured(4);

    const QString dateStr  = match.captured(2).trimmed(); // may be empty
    const QString timeStr  = match.captured(3);
    const QString dtString = dateStr.isEmpty()
        ? (QDate::currentDate().toString("yyyy-MM-dd") + " " + timeStr)
        : (dateStr + " " + timeStr);

    entry.timestamp = QDateTime::fromString(dtString, "yyyy-MM-dd HH:mm:ss");
    return entry;
}

LogLevel LogParser::levelFromString(const QString& token) {
    if (token == "DEBUG")   return LogLevel::Debug;
    if (token == "INFO")    return LogLevel::Info;
    if (token == "WARN" ||
        token == "WARNING") return LogLevel::Warning;
    if (token == "ERROR")   return LogLevel::Error;
    if (token == "FATAL")   return LogLevel::Fatal;
    return LogLevel::Unknown;
}
