#ifndef BATTLE_CITY_GAME_HPP
#define BATTLE_CITY_GAME_HPP

#include "shape.hpp"
#include <QFile>
#include <QList>
#include <QObject>
#include <QPair>
#include <QQmlEngine>
#include <QRect>
#include <QString>
#include <QTextStream>
#include <QTime>
#include <QTimer>

enum Behavior
{
    Movement,
    Shoot
};

class Game : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QList<Shape*> tankList READ tankList)
    Q_PROPERTY(QList<Shape*> gameItemsContainer READ getGameItemsContainer)
    Q_PROPERTY(int windowWidth READ windowWidth WRITE setWindowWidth NOTIFY windowWidthChanged)
    Q_PROPERTY(int windowHeigth READ windowHeigth WRITE setWindowHeigth NOTIFY windowsHeigthChanged)
    Q_PROPERTY(Shape* shooter READ shooter WRITE setShooter NOTIFY shooterChanged)
    Q_PROPERTY(int tanksOnLevel READ tanksOnLevel WRITE setTanksOnLevel NOTIFY tankOnLevelChanged)
    Q_PROPERTY(int lifes READ lifes WRITE setLifes NOTIFY lifesChanged)
    Q_PROPERTY(int qty READ getQty)

    int m_windowWidth{0};
    int m_windowHeigth{0};
    int m_AiTanksOnLevel{0};
    int m_PlayersLifes{0};

    QList<Shape*> m_tankList;
    QList<Shape*> m_tileList;
    QList<Shape*> m_gameItemsContainer;
    QPointer<Shape> m_shooter{nullptr};
    QString m_map = "";
    QTimer* globalTimer{nullptr};
    QTimer* bulletMoveTimer{nullptr};
    Shape* m_base{nullptr};

  public:
    explicit Game(QObject* parent = 0);

    bool initTiles();
    bool checkMovement();
    bool isMapLoaded();
    void initGameContainer();
    int windowHeigth() const;
    int windowWidth() const;
    int getQty() const;

    Q_INVOKABLE Shape* getTile(int index);
    Q_INVOKABLE Shape* getItem(int index);

    QList<Shape*> getGameItemsContainer() const;
    QList<Shape*> tankList() const;
    QList<Shape*> tileList() const;

    void setWindowWidth(int windowWidth);
    void setWindowHeigth(int windowHeigth);

    Q_INVOKABLE bool move(Shape* movingShape, Direction::Value moveDir);
    Q_INVOKABLE bool isMovePossible(Shape* movingShape, Direction::Value moveDir) const;
    Q_INVOKABLE Shape* shoot(Shape* shooter);

    int shotOrMove();
    Direction::Value randomMove();
    void init();

    Shape* shooter() const;
    void setShooter(Shape* shooter);
    bool isGameOver();

    int tanksOnLevel() const;
    void setTanksOnLevel(int value);

    Q_INVOKABLE Shape* createEnemyTank();
    Q_INVOKABLE Shape* createPlayerTank();
    int lifes() const;
    void setLifes(int lifes);

    void check();

  signals:
    void bulletCreated(Shape* bullet);
    void gameOver();
    void gameStarted();
    void windowWidthChanged(int w);
    void windowsHeigthChanged(int h);
    void shooterChanged(Shape*);
    void tankOnLevelChanged(int tanks);
    void lifesChanged(int lifes);
    void createEnemy();
    void createPlayer();

  private:
    Shape* blockingObject(const Shape* movingShape, const QRect& next, Direction::Value direction) const;
    void hitTarget(Shape* bullet, Shape* target);
    void removeBullet(Shape* bullet);

  private slots:
    void startGame();
};

#endif // BATTLE_CITY_GAME_HPP
