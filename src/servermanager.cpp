#include "servermanager.h"

#include <QDir>
#include <QFileInfo>

ServerManager::ServerManager(QObject *parent) : QObject(parent) {}

ServerManager::~ServerManager()
{
    killProcess();
}

// ── Property setters ────────────────────────────────────────────────────────

void ServerManager::setProjectPath(const QString &path)
{
    if (m_projectPath == path) return;
    m_projectPath = path;
    emit projectPathChanged();
}

void ServerManager::setPort(int port)
{
    if (m_port == port) return;
    m_port = port;
    emit portChanged();
}

// ── Public slots ────────────────────────────────────────────────────────────

void ServerManager::createAndStart(const QString &folderPath)
{
    const QString path = folderPath.trimmed();
    if (path.isEmpty()) {
        appendLog(QStringLiteral("[phpgui] No path provided."));
        return;
    }

    if (!QDir().mkpath(path)) {
        appendLog(QStringLiteral("[phpgui] Could not create folder: ") + path);
        return;
    }

    appendLog(QStringLiteral("[phpgui] Folder ready: ") + path);
    setProjectPath(path);
    startServer();
}

void ServerManager::startServer()
{
    const QString path = m_projectPath.trimmed();

    if (path.isEmpty()) {
        appendLog(QStringLiteral("[phpgui] No project path set. Enter or browse a folder."));
        return;
    }

    if (!QFileInfo::exists(path)) {
        appendLog(QStringLiteral("[phpgui] Path does not exist: ") + path +
                  QStringLiteral("\nUse 'New Project' to create it first."));
        return;
    }

    killProcess(); // stop any existing server

    m_process = new QProcess(this);
    connect(m_process, &QProcess::readyReadStandardOutput, this, &ServerManager::onStdout);
    connect(m_process, &QProcess::readyReadStandardError,  this, &ServerManager::onStderr);
    connect(m_process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, &ServerManager::onProcessFinished);
    connect(m_process, &QProcess::errorOccurred, this, &ServerManager::onProcessError);

    const QString addr = QStringLiteral("localhost:") + QString::number(m_port);
    m_process->start(QStringLiteral("php"),
                     {QStringLiteral("-S"), addr,
                      QStringLiteral("-t"), path});

    if (!m_process->waitForStarted(2000)) {
        appendLog(QStringLiteral("[phpgui] Failed to start PHP. Is php installed and in PATH?"));
        delete m_process;
        m_process = nullptr;
        setStatus(QStringLiteral("Error — PHP not found"));
        return;
    }

    setRunning(true);
    setStatus(QStringLiteral("Running — http://") + addr);
    appendLog(QStringLiteral("[phpgui] php -S ") + addr +
              QStringLiteral(" -t ") + path);
}

void ServerManager::stopServer()
{
    if (!m_running) return;
    killProcess();
    setStatus(QStringLiteral("Stopped"));
    appendLog(QStringLiteral("[phpgui] Server stopped."));
}

void ServerManager::clearLog()
{
    m_log.clear();
    emit logChanged();
}

// ── Private slots ───────────────────────────────────────────────────────────

void ServerManager::onStdout()
{
    if (!m_process) return;
    const QString out = QString::fromUtf8(m_process->readAllStandardOutput()).trimmed();
    if (!out.isEmpty()) appendLog(out);
}

void ServerManager::onStderr()
{
    if (!m_process) return;
    const QString err = QString::fromUtf8(m_process->readAllStandardError()).trimmed();
    if (!err.isEmpty()) appendLog(err);
}

void ServerManager::onProcessFinished(int exitCode, QProcess::ExitStatus)
{
    Q_UNUSED(exitCode)
    if (m_running) {
        setRunning(false);
        setStatus(QStringLiteral("Stopped (server exited)"));
        appendLog(QStringLiteral("[phpgui] PHP server process ended."));
    }
    if (m_process) {
        m_process->deleteLater();
        m_process = nullptr;
    }
}

void ServerManager::onProcessError(QProcess::ProcessError error)
{
    if (error == QProcess::FailedToStart) {
        appendLog(QStringLiteral("[phpgui] Failed to start PHP. Is php installed?"));
        setStatus(QStringLiteral("Error — PHP not found"));
        setRunning(false);
    }
}

// ── Helpers ─────────────────────────────────────────────────────────────────

void ServerManager::appendLog(const QString &msg)
{
    if (!m_log.isEmpty()) m_log += QLatin1Char('\n');
    m_log += msg;
    emit logChanged();
}

void ServerManager::setStatus(const QString &s)
{
    if (m_status == s) return;
    m_status = s;
    emit statusChanged();
}

void ServerManager::setRunning(bool r)
{
    if (m_running == r) return;
    m_running = r;
    emit runningChanged();
}

void ServerManager::killProcess()
{
    if (!m_process) return;
    QProcess *proc = m_process;
    m_process = nullptr;          // null first so re-entrant signals are no-ops
    proc->disconnect(this);       // stop finished/error slots from firing during wait
    proc->kill();
    proc->waitForFinished(2000);
    proc->deleteLater();
    setRunning(false);
}
