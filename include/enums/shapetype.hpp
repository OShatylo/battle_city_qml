#ifndef BATTLE_CITY_ENUMS_SHAPETYPE_HPP
#define BATTLE_CITY_ENUMS_SHAPETYPE_HPP

#include <QObject>
#include <QtQml/qqmlregistration.h>

class ShapeType
{
    Q_GADGET
    QML_NAMED_ELEMENT(ShapeType)
    QML_UNCREATABLE("Enums only")

  public:
    enum class Value
    {
        Empty = 0,
        Brick,
        Concrete,
        Sand,
        Water,
        Ice,
        Forest,
        AiTank,
        Bullet,
        PlayerTank,
        Base
    };
    Q_ENUM(Value)
};

#endif // BATTLE_CITY_ENUMS_SHAPETYPE_HPP
