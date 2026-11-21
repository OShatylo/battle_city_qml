#include "game.hpp"

#include <QRandomGenerator>
#include <QTime>
#include <array>
#include <limits>

namespace
{
constexpr int step = 13;
constexpr int width = 676;
constexpr int heigth = 676;
constexpr int tileWidth = 26;
constexpr int tileHeigth = 26;
constexpr int tankWidth = 52;
constexpr int tankHeigth = 52;
constexpr int tanks_per_level = 20;
constexpr int player_lifes = 3;
constexpr int tick_interval_ms = 50;
constexpr int direction_count = 4;
constexpr int ai_behavior_options = 9;
constexpr int base_start_x = (width - tankWidth) / 2;
constexpr int base_start_y = heigth - tankHeigth;
constexpr int player_start_x = 221;
constexpr int base_initial_hp = 1;
constexpr int bullet_initial_hp = 1;
constexpr int bullet_damage = 1;
constexpr std::array<int, 3> enemy_start_positions_x = {player_start_x, base_start_x, width - tankWidth};
constexpr char level_resource_path[] = ":/levels/level1_tile.txt";

enum Behavior
{
    Movement,
    Shoot
};

QRect nextRect(const Shape* shape, Direction::Value direction)
{
    const QRect rect = shape->shapeRect();
    switch (direction)
    {
    case Direction::Value::Up: {
        return rect.translated(0, -step);
    }
    case Direction::Value::Right: {
        return rect.translated(step, 0);
    }
    case Direction::Value::Down: {
        return rect.translated(0, step);
    }
    case Direction::Value::Left: {
        return rect.translated(-step, 0);
    }
    }
    return {};
}

bool blocksMovement(const Shape* moving, const Shape* other)
{
    if (moving == other || other->hp() <= 0)
    {
        return false;
    }

    if (moving->type() == ShapeType::Value::Bullet && moving->shooter() == other)
    {
        return false;
    }

    const auto type = other->type();

    const bool solid = type == ShapeType::Value::Brick || type == ShapeType::Value::Concrete ||
                       type == ShapeType::Value::AiTank || type == ShapeType::Value::PlayerTank ||
                       type == ShapeType::Value::Base;

    const bool waterBlocks = type == ShapeType::Value::Water && moving->type() != ShapeType::Value::Bullet;

    return solid || waterBlocks;
}
} // namespace

Game::Game(QObject* parent) : QObject(parent)
{
    setWindowHeigth(heigth);
    setWindowWidth(width);

    m_PlayersLifes = player_lifes;
    m_AiTanksOnLevel = tanks_per_level;

    globalTimer = new QTimer(this);

    init();

    connect(globalTimer, &QTimer::timeout, this, &Game::startGame);

    globalTimer->start(tick_interval_ms);
}

int Game::lifes() const
{
    return m_PlayersLifes;
}

void Game::setLifes(int lifes)
{
    if (m_PlayersLifes != lifes)
    {
        m_PlayersLifes = lifes;
        emit lifesChanged(lifes);
    }
}

void Game::init()
{
    initTiles();
    initGameContainer();
}

void Game::initGameContainer()
{
    for (int i = 0; i < m_tileList.size(); i++)
    {
        m_gameItemsContainer.append(m_tileList.at(i));
    }
    m_base = new Shape(this);
    m_base->setYCoord(base_start_y);
    m_base->setXCoord(base_start_x);
    m_base->setHp(base_initial_hp);
    m_base->setType(ShapeType::Value::Base);
    m_base->setHeight(tankHeigth);
    m_base->setWidth(tankWidth);
    m_gameItemsContainer.append(m_base);
    createPlayerTank();
    createEnemyTank();
}
Shape* Game::createPlayerTank()
{
    Shape* userTank = new Shape(this);
    userTank->setYCoord(heigth - tankHeigth - step);
    userTank->setXCoord(player_start_x);
    userTank->setType(ShapeType::Value::PlayerTank);
    userTank->setHeight(tankHeigth);
    userTank->setWidth(tankWidth);
    addTank(userTank);
    setLifes(m_PlayersLifes - 1);

    return userTank;
}

int Game::tanksOnLevel() const
{
    return m_AiTanksOnLevel;
}

void Game::setTanksOnLevel(int value)
{
    if (m_AiTanksOnLevel != value)
    {
        m_AiTanksOnLevel = value;
        emit tankOnLevelChanged(value);
    }
}
Shape* Game::shooter() const
{
    return m_shooter.data();
}

void Game::setShooter(Shape* shooter)
{
    if (m_shooter.data() != shooter)
    {
        m_shooter = shooter;
        emit shooterChanged(shooter);
    }
}

bool Game::isGameOver()
{
    if (!m_AiTanksOnLevel || !m_PlayersLifes || !m_base->hp())
    {
        emit gameOver();

        return true;
    }
    return false;
}

QList<Shape*> Game::getGameItemsContainer() const
{
    return m_gameItemsContainer;
}

bool Game::isMapLoaded()
{
    QFile fl(QString::fromLatin1(level_resource_path));
    if (!fl.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        return 0;
    }
    QTextStream in(&fl);
    QString str(fl.readLine());
    m_map = str;

    if (!m_map.isEmpty())
    {
        return true;
    }
    return false;
}

bool Game::isMovePossible(Shape* movingShape, Direction::Value moveDir) const
{
    if (!movingShape || movingShape->hp() <= 0)
    {
        return false;
    }

    const auto next = nextRect(movingShape, moveDir);
    return next.isValid() && QRect(0, 0, width, heigth).contains(next) &&
           blockingObject(movingShape, next, moveDir) == nullptr;
}

Shape* Game::blockingObject(const Shape* movingShape, const QRect& next, Direction::Value direction) const
{
    const bool isBullet = movingShape->type() == ShapeType::Value::Bullet;
    const auto area = isBullet ? movingShape->shapeRect().united(next) : next;
    Shape* target = nullptr;
    auto nearest = std::numeric_limits<int>::max();
    for (Shape* other : m_gameItemsContainer)
    {
        if (!blocksMovement(movingShape, other) || !area.intersects(other->shapeRect()))
        {
            continue;
        }
        if (!isBullet)
        {
            return other;
        }
        int distance = 0;
        switch (direction)
        {
        case Direction::Value::Up: {
            distance = movingShape->shapeRect().top() - other->shapeRect().bottom();
            break;
        }
        case Direction::Value::Right: {
            distance = other->shapeRect().left() - movingShape->shapeRect().right();
            break;
        }
        case Direction::Value::Down: {
            distance = other->shapeRect().top() - movingShape->shapeRect().bottom();
            break;
        }
        case Direction::Value::Left: {
            distance = movingShape->shapeRect().left() - other->shapeRect().right();
            break;
        }
        }
        distance = qMax(0, distance);
        if (distance < nearest)
        {
            nearest = distance;
            target = other;
        }
    }
    return target;
}

void Game::removeBullet(Shape* bullet)
{
    m_gameItemsContainer.removeOne(bullet);
    bullet->setHp(0);
    bullet->deleteLater();
}

void Game::addTank(Shape* tank)
{
    m_gameItemsContainer.append(tank);
    m_tankList.append(tank);
    connect(tank, &Shape::hpChanged, this, [this, tank](int hp) {
        if (hp <= 0)
        {
            removeTank(tank);
        }
    });
}

void Game::removeTank(Shape* tank)
{
    if (!m_tankList.removeOne(tank))
    {
        return;
    }

    m_gameItemsContainer.removeOne(tank);
    if (m_shooter.data() == tank)
    {
        setShooter(nullptr);
    }
    tank->setHp(0);
    tank->deleteLater();
}

void Game::hitTarget(Shape* bullet, Shape* target)
{
    if (target->type() != ShapeType::Value::Concrete)
    {
        const int hp = qMax(0, target->hp() - bullet_damage);
        if (hp == 0 && target->type() != ShapeType::Value::PlayerTank && target->type() != ShapeType::Value::AiTank)
        {
            target->setType(ShapeType::Value::Empty);
        }
        target->setHp(hp);
    }
    removeBullet(bullet);
}

Direction::Value Game::randomMove()
{
    return static_cast<Direction::Value>(QRandomGenerator::global()->bounded(direction_count));
}

int Game::shotOrMove()
{
    auto sOm = QRandomGenerator::global()->bounded(ai_behavior_options);
    return sOm;
}

void Game::check()
{
    bool isAiTank = false;
    bool isPlayerTank = false;

    for (const auto* object : m_gameItemsContainer)
    {
        if (object->type() == ShapeType::Value::PlayerTank)
        {
            isPlayerTank = true;
        }
        else if (object->type() == ShapeType::Value::AiTank)
        {
            isAiTank = true;
        }

        if (isPlayerTank && isAiTank)
        {
            break;
        }
    }

    if (!isAiTank && m_AiTanksOnLevel > 0)
    {
        emit createEnemy();
    }

    if (!isPlayerTank && m_PlayersLifes > 0)
    {
        emit createPlayer();
    }
}

void Game::startGame()
{
    const auto objects = m_gameItemsContainer;
    for (Shape* object : objects)
    {
        if (object->hp() <= 0)
        {
            continue;
        }
        if (object->type() == ShapeType::Value::AiTank)
        {
            const int behavior = shotOrMove();
            if (behavior == ::Behavior::Movement)
            {
                move(object, randomMove());
            }
            else if (behavior == ::Behavior::Shoot)
            {
                shoot(object);
            }
        }
        else if (object->type() == ShapeType::Value::Bullet)
        {
            move(object, object->direction());
        }
    }

    check();

    if (isGameOver())
    {
        globalTimer->blockSignals(true);
    }
}

bool Game::move(Shape* movingShape, Direction::Value moveDir)
{
    if (!movingShape || movingShape->hp() <= 0)
    {
        return false;
    }

    const auto next = nextRect(movingShape, moveDir);
    if (!next.isValid())
    {
        return false;
    }

    movingShape->setDirection(moveDir);
    if (movingShape->type() == ShapeType::Value::Bullet)
    {
        if (Shape* target = blockingObject(movingShape, next, moveDir))
        {
            hitTarget(movingShape, target);
            return false;
        }
        if (!QRect(0, 0, width, heigth).contains(next))
        {
            removeBullet(movingShape);
            return false;
        }
    }
    else if (!isMovePossible(movingShape, moveDir))
    {
        return false;
    }

    movingShape->setXCoord(next.x());
    movingShape->setYCoord(next.y());
    return true;
}

Shape* Game::shoot(Shape* shooter)
{
    if (!shooter || shooter->hp() <= 0)
    {
        return nullptr;
    }

    auto* bullet = new Shape(this);
    bullet->setShooter(shooter);
    QQmlEngine::setObjectOwnership(bullet, QQmlEngine::CppOwnership);
    bullet->setType(ShapeType::Value::Bullet);
    bullet->setWidth(tileWidth);
    bullet->setHeight(tileHeigth);
    bullet->setDirection(shooter->direction());
    bullet->setXCoord(shooter->xCoord() + (shooter->width() - bullet->width()) / 2);
    bullet->setYCoord(shooter->yCoord() + (shooter->height() - bullet->height()) / 2);
    bullet->setHp(bullet_initial_hp);
    m_gameItemsContainer.append(bullet);

    emit bulletCreated(bullet);
    return bullet;
}

bool Game::initTiles()
{
    isMapLoaded();
    int level = 0;
    for (int i = 0; i < m_map.size(); i++)
    {
        Shape* tile = new Shape(this);
        tile->setType(static_cast<ShapeType::Value>(m_map[i].digitValue()));
        tile->setHeight(tileHeigth);
        tile->setWidth(tileWidth);
        m_tileList.append(tile);
    }
    for (int i = 0; i < (m_tileList.size() / tileWidth); i++)
    {
        for (int j = 0; j < (m_tileList.size() / tileWidth); j++)
        {
            m_tileList[i * m_tileList.size() / tileWidth + j]->setXCoord(tileWidth * j);
        }
    }

    for (int i = 0; i < m_tileList.size(); i++)
    {
        m_tileList[i]->setYCoord(level * tileHeigth);
        if (i > 0 && (i + 1) % tileHeigth == 0)
        {
            level += 1;
        }
    }
    for (int i = 0; i < m_tileList.size(); i++)
    {
        m_tileList.at(i)->setShapeRect(QRect(m_tileList.at(i)->xCoord(), m_tileList.at(i)->yCoord(),
                                             m_tileList.at(i)->width(), m_tileList.at(i)->height()));
    }
    return true;
}
int Game::windowWidth() const
{
    return m_windowWidth;
}

void Game::setWindowWidth(int windowWidth)
{
    if (windowWidth != m_windowWidth)
    {
        m_windowWidth = windowWidth;
        emit windowWidthChanged(windowWidth);
    }
}

int Game::windowHeigth() const
{
    return m_windowHeigth;
}

void Game::setWindowHeigth(int windowHeigth)
{
    if (windowHeigth != m_windowHeigth)
    {
        m_windowHeigth = windowHeigth;
        emit windowsHeigthChanged(windowHeigth);
    }
}

Shape* Game::createEnemyTank()
{
    const auto position = QRandomGenerator::global()->bounded(static_cast<int>(enemy_start_positions_x.size()));

    if (m_AiTanksOnLevel)
    {
        Shape* aiTank = new Shape(this);
        aiTank->setType(ShapeType::Value::AiTank);
        aiTank->setYCoord(0);
        aiTank->setXCoord(enemy_start_positions_x[position]);
        aiTank->setHeight(tankHeigth);
        aiTank->setWidth(tankWidth);
        addTank(aiTank);
        setTanksOnLevel(m_AiTanksOnLevel - 1);

        return aiTank;
    }
    return nullptr;
}

QList<Shape*> Game::tankList() const
{
    return m_tankList;
}

QList<Shape*> Game::tileList() const
{
    return m_tileList;
}

Shape* Game::getTile(int index)
{
    return m_tileList[index];
}

Shape* Game::getItem(int index)
{
    return m_gameItemsContainer[index];
}
int Game::getQty() const
{
    return m_gameItemsContainer.size();
}
