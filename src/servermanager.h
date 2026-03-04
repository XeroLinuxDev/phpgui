#pragma once
#include <QObject>
#include <QProcess>
#include <QString>
#include <QTimer>
#include <QtQml/qqmlregistration.h>

class ServerManager : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(QString status   READ status   NOTIFY statusChanged)
    Q_PROPERTY(QString log      READ log      NOTIFY logChanged)
    Q_PROPERTY(QString projectPath READ projectPath WRITE setProjectPath NOTIFY projectPathChanged)
    Q_PROPERTY(bool    running  READ running  NOTIFY runningChanged)
    Q_PROPERTY(int     port     READ port     WRITE setPort     NOTIFY portChanged)

public:
    explicit ServerManager(QObject *parent = nullptr);
    ~ServerManager() override;

    QString status()      const { return m_status; }
    QString log()         const { return m_log; }
    QString projectPath() const { return m_projectPath; }
    bool    running()     const { return m_running; }
    int     port()        const { return m_port; }

    void setProjectPath(const QString &path);
    void setPort(int port);

public slots:
    // Create folder (and parents) then start the server there
    void createAndStart(const QString &folderPath);
    // Start server using current projectPath
    void startServer();
    // Kill the running server
    void stopServer();
    // Wipe the log display
    void clearLog();

signals:
    void statusChanged();
    void logChanged();
    void projectPathChanged();
    void runningChanged();
    void portChanged();

private slots:
    void onStdout();
    void onStderr();
    void onProcessFinished(int exitCode, QProcess::ExitStatus exitStatus);
    void onProcessError(QProcess::ProcessError error);

private:
    void appendLog(const QString &msg);
    void setStatus(const QString &s);
    void setRunning(bool r);
    void killProcess();

    QProcess *m_process = nullptr;
    QString   m_status      = QStringLiteral("Idle — no server running");
    QString   m_log;
    QString   m_projectPath;
    bool      m_running     = false;
    int       m_port        = 8000;
};
