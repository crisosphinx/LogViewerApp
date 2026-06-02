#include "LogFilterProxyModel.h"
#include "LogModel.h"

LogFilterProxyModel::LogFilterProxyModel(QObject* parent)
    : QSortFilterProxyModel(parent) {}

void LogFilterProxyModel::setLevelFilter(const LogLevel level, const bool enabled) {
    if (!enabled)
        m_hiddenLevels.insert(level);
    else
        m_hiddenLevels.remove(level);

    beginFilterChange();
    endFilterChange();
}

void LogFilterProxyModel::setSearchText(const QString& text) {
    m_searchText = text.toLower();
    beginFilterChange();
    endFilterChange();
}

bool LogFilterProxyModel::filterAcceptsRow(const int sourceRow, const QModelIndex& sourceParent) const {
    const LogModel* model = qobject_cast<LogModel*>(sourceModel());
    if (!model) return true;

    const LogEntry& entry = model->entryAt(sourceRow);

    if (m_hiddenLevels.contains(entry.level))
        return false;

    if (!m_searchText.isEmpty()) {
        if (!entry.message.contains(m_searchText, Qt::CaseInsensitive) &&
            !entry.raw.contains(m_searchText, Qt::CaseInsensitive))
            return false;
    }

    return true;
}