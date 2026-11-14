#ifndef BATTLE_CITY_ENUMS_DIRECTION_HPP
#define BATTLE_CITY_ENUMS_DIRECTION_HPP

#include <QObject>
#include <QtQml/qqmlregistration.h>

class Direction
{
    Q_GADGET
    QML_NAMED_ELEMENT(Direction)
    QML_UNCREATABLE("Enums only")

  public:
    enum class Value
    {
        Up = 0,
        Right,
        Down,
        Left
    };

    Q_ENUM(Value)
};

#endif // BATTLE_CITY_ENUMS_DIRECTION_HPP
