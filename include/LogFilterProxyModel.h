#pragma once

#include "LogEntry.h"
#include <QSortFilterProxyModel>
#include <QSet>

class LogFilterProxyModel : public QSortFilterProxyModel {
    Q_OBJECT

public:
    explicit LogFilterProxyModel(QObject* parent = nullptr);

    void setLevelFilter(LogLevel level, bool enabled);
    void setSearchText(const QString& text);

protected:
    [[nodiscard]] bool filterAcceptsRow(int sourceRow, const QModelIndex& sourceParent) const override;

private:
    QSet<LogLevel> m_hiddenLevels;
    QString        m_searchText;
};
