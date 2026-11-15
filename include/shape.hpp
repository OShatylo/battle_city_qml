#ifndef BATTLE_CITY_SHAPE_HPP
#define BATTLE_CITY_SHAPE_HPP

#include "enums/direction.hpp"
#include "enums/shapetype.hpp"

#include <QPointer>
#include <QRect>

class Shape : public QObject
{
    Q_OBJECT

    Q_PROPERTY(int xCoord READ xCoord WRITE setXCoord NOTIFY xCoordChanged)
    Q_PROPERTY(int yCoord READ yCoord WRITE setYCoord NOTIFY yCoordChanged)
    Q_PROPERTY(int width READ width WRITE setWidth NOTIFY widthChanged)
    Q_PROPERTY(int height READ height WRITE setHeight NOTIFY heightChanged)
    Q_PROPERTY(ShapeType::Value type READ type WRITE setType NOTIFY typeChanged)
    Q_PROPERTY(QString source READ source WRITE setSource NOTIFY sourceChanged)
    Q_PROPERTY(Direction::Value direction READ direction WRITE setDirection NOTIFY directionChanged)
    Q_PROPERTY(int hp READ hp WRITE setHp NOTIFY hpChanged)
    Q_PROPERTY(bool traversable READ traversable WRITE setTraversable NOTIFY traversableChanged)
    Q_PROPERTY(QRect shapeRect READ shapeRect WRITE setShapeRect NOTIFY shapeRectChanged)

  public:
    explicit Shape(QObject* parent = 0);
    Q_INVOKABLE void setYCoord(int yCoord);
    Q_INVOKABLE void setXCoord(int xCoord);

    void setType(ShapeType::Value type);

    void setSource(const QString& source);
    void setDirection(Direction::Value direction);
    void setHp(int hp);

    int yCoord() const;
    int xCoord() const;
    int hp() const;
    ShapeType::Value type() const;

    QString source() const;
    Direction::Value direction() const;

    bool traversable() const;
    void setTraversable(bool traversable);

    QRect shapeRect() const;

    int width() const;
    void setWidth(int width);

    int height() const;
    void setHeight(int height);

    Q_INVOKABLE int shapeRectCenterX();
    Q_INVOKABLE int shapeRectCenterY();

    void setShapeRect(const QRect& shapeRect);

    Shape* shooter() const;
    void setShooter(Shape* shooter);

  private:
    int m_xCoord;
    int m_yCoord;
    int m_width;
    int m_height;

    ShapeType::Value m_type;
    QString m_source;
    Direction::Value m_direction;
    int m_hp;
    bool m_traversable;

    QRect m_shapeRect;
    QPointer<Shape> m_shooter;

  signals:
    void xCoordChanged(int x);
    void yCoordChanged(int y);
    void widthChanged(int w);
    void heightChanged(int h);
    void shapeRectChanged();
    void typeChanged(ShapeType::Value type);
    void sourceChanged(QString src);
    void directionChanged(Direction::Value dir);
    void hpChanged(int health);
    void traversableChanged(bool tr);
};

#endif // BATTLE_CITY_SHAPE_HPP
