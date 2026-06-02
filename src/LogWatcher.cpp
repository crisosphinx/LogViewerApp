#include "LogWatcher.h"
#include <QTextStream>

LogWatcher::LogWatcher(QObject* parent) : QObject(parent) {
    connect(&m_watcher, &QFileSystemWatcher::fileChanged,
            this, &LogWatcher::onFileChanged);
}

bool LogWatcher::watchFile(const QString& path) {
    stopWatching();

    m_file.setFileName(path);
    if (!m_file.open(QIODevice::ReadOnly | QIODevice::Text))
        return false;

    // Read all existing content first
    QStringList existingLines;
    QTextStream stream(&m_file);
    while (!stream.atEnd())
        existingLines << stream.readLine();

    m_lastPos = m_file.pos();

    if (!existingLines.isEmpty())
        emit newLines(existingLines);

    m_watcher.addPath(path);
    return true;
}

void LogWatcher::stopWatching() {
    if (!m_watcher.files().isEmpty())
        m_watcher.removePaths(m_watcher.files());
    if (m_file.isOpen())
        m_file.close();
    m_lastPos = 0;
}

void LogWatcher::onFileChanged(const QString& path) {
    if (!m_file.isOpen()) return;

    // Handle log rotation: file shrank
    if (m_file.size() < m_lastPos) {
        m_lastPos = 0;
        m_file.seek(0);
    } else {
        m_file.seek(m_lastPos);
    }

    QStringList lines;
    QTextStream stream(&m_file);
    while (!stream.atEnd())
        lines << stream.readLine();

    m_lastPos = m_file.pos();

    if (!lines.isEmpty())
        emit newLines(lines);

    // Re-watch if the file was replaced (some loggers do this)
    if (!m_watcher.files().contains(path))
        m_watcher.addPath(path);
}