#include <QFontDatabase>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickStyle>

#include "GameBridge.h"

// QML entry point. The console program still uses main.cpp.
int main(int argc, char* argv[]) {
    QGuiApplication app(argc, argv);
    QGuiApplication::setApplicationName(QStringLiteral("Board Games"));
    QGuiApplication::setOrganizationName(QStringLiteral("FCAI"));

    QQuickStyle::setStyle(QStringLiteral("Basic")); // same look on every PC
    QFontDatabase::addApplicationFont(QStringLiteral(":/fonts/PressStart2P-Regular.ttf")); // 8-bit font

    GameBridge bridge; // QML talks to the C++ games through this object, named "Game" in QML

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty(QStringLiteral("Game"), &bridge);
    QObject::connect(
        &engine, &QQmlApplicationEngine::objectCreationFailed, &app,
        []() { QCoreApplication::exit(-1); }, Qt::QueuedConnection);

    engine.loadFromModule("BoardGames", "Main");
    return app.exec();
}
