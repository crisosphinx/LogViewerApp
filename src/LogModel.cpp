#include "LogModel.h"
#include <QFont>

LogModel::LogModel(QObject* parent) : QAbstractTableModel(parent) {}

void LogModel::appendEntries(const QVector<LogEntry>& entries) {
    if (entries.isEmpty()) return;

    const int first = static_cast<int>(m_entries.size());
    const int last  = first + static_cast<int>(entries.size()) - 1;

    beginInsertRows({}, first, last);
    for (const auto& e : entries)
        m_entries.push_back(e);
    endInsertRows();
}

void LogModel::clear() {
    beginResetModel();
    m_entries.clear();
    endResetModel();
}

const LogEntry& LogModel::entryAt(const int row) const {
    return m_entries.at(static_cast<size_t>(row));
}

int LogModel::rowCount(const QModelIndex&) const {
    return static_cast<int>(m_entries.size());
}

int LogModel::columnCount(const QModelIndex&) const {
    return ColCount;
}

QVariant LogModel::data(const QModelIndex& index, const int role) const {
    if (!index.isValid() || index.row() >= rowCount({}))
        return {};

    const LogEntry& entry = m_entries.at(static_cast<size_t>(index.row()));

    if (role == Qt::DisplayRole) {
        switch (index.column()) {
            case ColLevel:
                return entry.isStructured() ? labelForLevel(entry.level) : QStringLiteral("PLAIN");
            case ColTimestamp:
                return entry.timestamp.isValid()
                    ? entry.timestamp.toString("HH:mm:ss")
                    : QString("-");
            case ColMessage:
                return entry.message;
            default: ;
        }
    }

    if (role == Qt::ForegroundRole) {
        return colorForLevel(entry.level);
    }

    if (role == Qt::FontRole && index.column() == ColLevel) {
        QFont f;
        f.setBold(true);
        return f;
    }

    if (role == Qt::ToolTipRole) {
        return entry.raw;
    }

    return {};
}

QVariant LogModel::headerData(const int section, const Qt::Orientation orientation, const int role) const {
    if (orientation != Qt::Horizontal || role != Qt::DisplayRole)
        return {};

    switch (section) {
        case ColLevel:     return "Level";
        case ColTimestamp: return "Time";
        case ColMessage:   return "Message";
        default: ; // pass
    }
    return {};
}

QColor LogModel::colorForLevel(const LogLevel level) {
    switch (level) {
        case LogLevel::Debug:   return {0x88, 0x88, 0x88};
        case LogLevel::Info:    return {0xCC, 0xCC, 0xCC};
        case LogLevel::Warning: return {0xFF, 0xCC, 0x00};
        case LogLevel::Error:   return {0xFF, 0x44, 0x44};
        case LogLevel::Fatal:   return {0xFF, 0x00, 0x66};
        default:                return {0xAA, 0xAA, 0xAA};
    }
}

QString LogModel::labelForLevel(const LogLevel level) {
    switch (level) {
        case LogLevel::Debug:   return "DEBUG";
        case LogLevel::Info:    return "INFO";
        case LogLevel::Warning: return "WARN";
        case LogLevel::Error:   return "ERROR";
        case LogLevel::Fatal:   return "FATAL";
        default:                return "?";
    }
}
