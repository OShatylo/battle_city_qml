#include "enums/direction.hpp"
#include "enums/shapetype.hpp"
#include "game.hpp"
#include "shape.hpp"
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlComponent>
#include <QQmlEngine>
int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    QQmlApplicationEngine appEngine;

    qmlRegisterType<Shape>("shape", 1, 0, "MyObject");
    qmlRegisterType<Game>("shape", 1, 0, "MyGame");
    qmlRegisterUncreatableMetaObject(Direction::staticMetaObject, "shape", 1, 0, "Direction", "Enums only");

    qmlRegisterUncreatableMetaObject(ShapeType::staticMetaObject, "shape", 1, 0, "ShapeType", "Enums only");
    appEngine.load(QUrl(QStringLiteral("qrc:/main.qml")));

    return app.exec();
}
