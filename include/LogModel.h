#pragma once

#include "LogEntry.h"
#include <QAbstractTableModel>
#include <QColor>
#include <vector>

class LogModel : public QAbstractTableModel {
    Q_OBJECT

public:
    enum Column {
        None,
        ColLevel,
        ColTimestamp,
        ColMessage,
        ColCount
    };

    explicit LogModel(QObject* parent = nullptr);

    void appendEntries(const QVector<LogEntry>& entries);
    void clear();

    [[nodiscard]] const LogEntry& entryAt(int row) const;

    // QAbstractTableModel interface
    [[nodiscard]] int rowCount(const QModelIndex& parent) const override;
    [[nodiscard]] int columnCount(const QModelIndex& parent) const override;
    [[nodiscard]] QVariant data(const QModelIndex& index, int role) const override;
    [[nodiscard]] QVariant headerData(int section, Qt::Orientation orientation, int role) const override;

private:
    static QColor colorForLevel(LogLevel level);
    static QString labelForLevel(LogLevel level);

    std::vector<LogEntry> m_entries;
};
