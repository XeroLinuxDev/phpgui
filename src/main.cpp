#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickWindow>
#include <KWindowEffects>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("PhpGUI"));
    app.setOrganizationName(QStringLiteral("phpgui"));
    app.setApplicationVersion(QStringLiteral("0.1.0"));

    QQmlApplicationEngine engine;

    // Enable blur behind each created root window
    QObject::connect(
        &engine, &QQmlApplicationEngine::objectCreated,
        &app, [](QObject *obj, const QUrl &) {
            auto *window = qobject_cast<QQuickWindow *>(obj);
            if (window) {
                window->setColor(Qt::transparent);
                KWindowEffects::enableBlurBehind(window, true);
            }
        },
        Qt::QueuedConnection);

    const QUrl qmlUrl(QStringLiteral("qrc:/com/phpgui/qml/main.qml"));
    engine.load(qmlUrl);

    if (engine.rootObjects().isEmpty()) {
        fprintf(stderr, "phpgui: failed to load QML\n");
        return 1;
    }

    return app.exec();
}
