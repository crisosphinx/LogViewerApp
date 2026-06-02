#pragma once

#include <QFileSystemWatcher>
#include <QFile>

class LogWatcher : public QObject {
    Q_OBJECT

public:
    explicit LogWatcher(QObject* parent = nullptr);

    bool watchFile(const QString& path);
    void stopWatching();

signals:
    void newLines(const QStringList& lines);

private slots:
    void onFileChanged(const QString& path);

private:
    QFileSystemWatcher m_watcher;
    QFile              m_file;
    qint64             m_lastPos = 0;
};
