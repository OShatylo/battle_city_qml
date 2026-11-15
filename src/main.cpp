#include "enums/direction.hpp"
#include "enums/shapetype.hpp"
#include "game.hpp"
#include "shape.hpp"
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlComponent>
#include <QQmlEngine>

namespace
{
constexpr char qml_module_uri[] = "shape";
constexpr int qml_major_version = 1;
constexpr int qml_minor_version = 0;
constexpr char main_qml_url[] = "qrc:/main.qml";
constexpr char enum_creation_error[] = "Enums only";
} // namespace

int main(int argc, char* argv[])
{
    QGuiApplication app(argc, argv);
    QQmlApplicationEngine appEngine;

    qmlRegisterType<Shape>(qml_module_uri, qml_major_version, qml_minor_version, "MyObject");
    qmlRegisterType<Game>(qml_module_uri, qml_major_version, qml_minor_version, "MyGame");
    qmlRegisterUncreatableMetaObject(Direction::staticMetaObject, qml_module_uri, qml_major_version, qml_minor_version,
                                     "Direction", enum_creation_error);

    qmlRegisterUncreatableMetaObject(ShapeType::staticMetaObject, qml_module_uri, qml_major_version, qml_minor_version,
                                     "ShapeType", enum_creation_error);
    appEngine.load(QUrl(QString::fromLatin1(main_qml_url)));

    return app.exec();
}
