#pragma once

#include <QMainWindow>
#include <QTableView>
#include <QToolBar>
#include <QLabel>
#include <QLineEdit>
#include <QCheckBox>

#include "LogModel.h"
#include "LogFilterProxyModel.h"
#include "LogWatcher.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void openFile();
    void onNewLines(const QStringList& lines) const;
    void onSearchChanged(const QString& text) const;
    void clearLog() const;

private:
    void setupUI();

    /**
     * Make a checkbox easily.
     *
     * @param label     Requires @ref QString for the label name.
     * @param level     Requires @ref LogLevel for the level. This identifies if it is a Warning, Log, Debug, Error, etc.
     * @param toolbar   Requires the parent @ref QToolBar to be passed into this.
     * @param checked
     * @return @ref QCheckBox object.
     */
    QCheckBox* makeCheckbox(const QString& label, LogLevel level, QToolBar* toolbar, bool checked);

    void setupToolbar();
    void setupStatusBar();
    static void applyDarkTheme();
    void updateStatusBar() const;

    // Core
    LogModel*            m_model   = nullptr;
    LogFilterProxyModel* m_filter  = nullptr;
    LogWatcher*          m_watcher = nullptr;

    // UI
    QTableView* m_tableView = nullptr;
    QLineEdit*  m_searchBox = nullptr;
    QLabel*     m_statusLabel = nullptr;

    // Filter checkboxes
    QCheckBox* m_cbDebug   = nullptr;
    QCheckBox* m_cbInfo    = nullptr;
    QCheckBox* m_cbWarn    = nullptr;
    QCheckBox* m_cbError   = nullptr;
    QCheckBox* m_cbFatal   = nullptr;

    bool m_autoScroll = true;
};
