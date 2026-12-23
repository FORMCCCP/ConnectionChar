#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "chatbridge.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    ChatBridge chat("127.0.0.1", 8888);

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("chat", &chat);
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("client", "Main");

    return QCoreApplication::exec();
}
