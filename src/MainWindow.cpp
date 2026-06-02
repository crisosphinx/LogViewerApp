#include "MainWindow.h"
#include "LogParser.h"

#include <QApplication>
#include <QFileDialog>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QWidget>
#include <QStatusBar>
#include <QMenuBar>
#include <QMenu>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("LogViewer");
    resize(1100, 700);

    m_model   = new LogModel(this);
    m_filter  = new LogFilterProxyModel(this);
    m_watcher = new LogWatcher(this);

    m_filter->setSourceModel(m_model);

    connect(m_watcher, &LogWatcher::newLines, this, &MainWindow::onNewLines);

    setupUI();
    setupToolbar();
    setupStatusBar();
    applyDarkTheme();
}

void MainWindow::setupUI() {
    // Generally speaking, clang will state that the memory is leaked if we create a new QWidget.
    // Let's instead create a new central widget and set it then assign it later.
    setCentralWidget(new QWidget);

    QWidget* central = centralWidget();

    m_tableView = new QTableView(central);
    m_tableView->setModel(m_filter);
    m_tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    m_tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_tableView->setShowGrid(false);
    m_tableView->setAlternatingRowColors(true);
    m_tableView->verticalHeader()->hide();
    m_tableView->horizontalHeader()->setStretchLastSection(true);
    m_tableView->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    m_tableView->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    m_tableView->setWordWrap(false);

    // Repeat. Same as above.
    central->setLayout(new QVBoxLayout);
    QVBoxLayout* layout = qobject_cast<QVBoxLayout*>(central->layout());
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(m_tableView);
}

QCheckBox* MainWindow::makeCheckbox(const QString& label, LogLevel level, QToolBar* toolbar, const bool checked = true) {
    QCheckBox* cb = new QCheckBox(label, toolbar);
    cb->setChecked(checked);
    toolbar->addWidget(cb);
    connect(cb, &QCheckBox::toggled, this, [this, level](const bool on) {
        m_filter->setLevelFilter(level, on);
        updateStatusBar();
    });
    return cb;
}

void MainWindow::setupToolbar() {
    // File Menu
    QMenu* fileMenu = menuBar()->addMenu("&File");
    QAction* openAct  = fileMenu->addAction("&Open Log File...");
    openAct->setShortcut(QKeySequence::Open);
    connect(openAct, &QAction::triggered, this, &MainWindow::openFile);

    const QAction* clearAct = fileMenu->addAction("&Clear");
    connect(clearAct, &QAction::triggered, this, &MainWindow::clearLog);

    // Toolbar
    QToolBar* toolbar = addToolBar("Controls");
    toolbar->setMovable(false);

    toolbar->addAction(openAct);
    toolbar->addSeparator();

    toolbar->addWidget(new QLabel("  Show: ", toolbar));
    m_cbDebug = makeCheckbox("DEBUG",   LogLevel::Debug,    toolbar);
    m_cbInfo  = makeCheckbox("INFO",    LogLevel::Info,     toolbar);
    m_cbWarn  = makeCheckbox("WARN",    LogLevel::Warning,  toolbar);
    m_cbError = makeCheckbox("ERROR",   LogLevel::Error,    toolbar);
    m_cbFatal = makeCheckbox("FATAL",   LogLevel::Fatal,    toolbar);

    toolbar->addSeparator();

    // Search
    toolbar->addWidget(new QLabel("  Search: ", toolbar));
    m_searchBox = new QLineEdit(toolbar);
    m_searchBox->setPlaceholderText("Filter messages...");
    m_searchBox->setFixedWidth(220);
    toolbar->addWidget(m_searchBox);
    connect(m_searchBox, &QLineEdit::textChanged, this, &MainWindow::onSearchChanged);

    // Auto-scroll toggle
    toolbar->addSeparator();
    toolbar->addWidget(new QCheckBox("Auto-scroll", toolbar));
    QCheckBox* autoScrollCb = qobject_cast<QCheckBox*>(toolbar->widgetForAction(toolbar->actions().last()));
    autoScrollCb->setChecked(true);
    connect(autoScrollCb, &QCheckBox::toggled, this, [this](const bool on) {
        m_autoScroll = on;
    });
}

void MainWindow::setupStatusBar() {
    m_statusLabel = new QLabel("No file loaded.");
    statusBar()->addWidget(m_statusLabel);
}

void MainWindow::openFile() {
    const QString path = QFileDialog::getOpenFileName(
        this, "Open Log File", QString(),
        "Log Files (*.log *.txt);;All Files (*)"
    );
    if (path.isEmpty()) return;

    m_model->clear();
    m_watcher->watchFile(path);
    setWindowTitle("LogViewer — " + path);
}

void MainWindow::onNewLines(const QStringList& lines) const {
    QVector<LogEntry> entries;
    entries.reserve(lines.size());
    for (const QString& line : lines) {
        if (!line.trimmed().isEmpty())
            entries.append(LogParser::parse(line));
    }
    m_model->appendEntries(entries);
    updateStatusBar();

    if (m_autoScroll)
        m_tableView->scrollToBottom();
}

void MainWindow::onSearchChanged(const QString& text) const {
    m_filter->setSearchText(text);
    updateStatusBar();
}

void MainWindow::clearLog() const {
    m_model->clear();
    updateStatusBar();
}

void MainWindow::updateStatusBar() const {
    const int total    = m_model->rowCount({});
    const int visible  = m_filter->rowCount();
    m_statusLabel->setText(
        QString("Showing %1 / %2 entries").arg(visible).arg(total)
    );
}

void MainWindow::applyDarkTheme() {
    qApp->setStyle("Fusion");
    QPalette p;
    p.setColor(QPalette::Window,          QColor(0x1E, 0x1E, 0x1E));
    p.setColor(QPalette::WindowText,      QColor(0xCC, 0xCC, 0xCC));
    p.setColor(QPalette::Base,            QColor(0x18, 0x18, 0x18));
    p.setColor(QPalette::AlternateBase,   QColor(0x22, 0x22, 0x22));
    p.setColor(QPalette::Text,            QColor(0xCC, 0xCC, 0xCC));
    p.setColor(QPalette::Button,          QColor(0x2D, 0x2D, 0x2D));
    p.setColor(QPalette::ButtonText,      QColor(0xCC, 0xCC, 0xCC));
    p.setColor(QPalette::Highlight,       QColor(0x26, 0x4F, 0x78));
    p.setColor(QPalette::HighlightedText, QColor(0xFF, 0xFF, 0xFF));
    p.setColor(QPalette::Mid,             QColor(0x33, 0x33, 0x33));
    qApp->setPalette(p);
}
