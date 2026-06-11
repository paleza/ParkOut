#include "GameController.h"

#include <QtConcurrent>
#include <QVariantMap>
#include <algorithm>

namespace {
QVector<Passenger> passengersFor(const QColor &color, int count, const QString &prefix)
{
    QVector<Passenger> passengers;
    passengers.reserve(count);
    for (int i = 0; i < count; ++i) {
        passengers.push_back(Passenger(QString("%1%2").arg(prefix).arg(i + 1), color));
    }
    return passengers;
}

void appendPassengers(QVector<Passenger> &target, const QColor &color, int count, const QString &prefix)
{
    const QVector<Passenger> generated = passengersFor(color, count, prefix);
    for (const Passenger &passenger : generated) {
        target.push_back(passenger);
    }
}
}

GameController::GameController(QObject *parent)
    : QObject(parent)
{
    m_levelCatalog = createLevels();

    connect(&m_levelWatcher, &QFutureWatcher<Level>::finished, this, [this]() {
        applyLevel(m_levelWatcher.result(), m_levelIndex);
        m_loading = false;
        emit loadingChanged();
    });

    connect(&m_elapsedTimer, &QTimer::timeout, this, [this]() {
        if (!won() && !m_loading) {
            ++m_state.elapsedSeconds;
            updateScore();
            emit stateChanged();
        }
    });
    m_elapsedTimer.start(1000);

    selectLevel(0);
}

bool GameController::loading() const { return m_loading; }
int GameController::boardRows() const { return m_level.board.rows(); }
int GameController::boardCols() const { return m_level.board.cols(); }
int GameController::levelIndex() const { return m_levelIndex; }
int GameController::unlockedLevel() const { return m_persistence.unlockedLevel(); }
int GameController::moves() const { return m_state.moves; }
int GameController::elapsedSeconds() const { return m_state.elapsedSeconds; }
int GameController::score() const { return m_state.score; }
int GameController::bestScore() const { return m_persistence.bestScore(m_levelIndex); }
int GameController::bestTime() const { return m_persistence.bestTime(m_levelIndex); }
bool GameController::won() const { return Validation::allObjectivesComplete(m_state.buses, m_state.passengers); }
bool GameController::lost() const
{
    const bool animationRunning = std::any_of(m_state.buses.cbegin(), m_state.buses.cend(), [](const Bus &bus) {
        return bus.status == BusStatus::Driving || bus.status == BusStatus::Boarding;
    });
    return !won() && !m_loading && !animationRunning && m_movableBusIds.isEmpty() && !m_state.buses.isEmpty();
}
QString GameController::message() const { return m_message; }

QVariantList GameController::levels() const
{
    QVariantList result;
    for (int i = 0; i < m_levelCatalog.size(); ++i) {
        QVariantMap item;
        item["index"] = i;
        item["name"] = m_levelCatalog[i].name;
        item["locked"] = i > m_persistence.unlockedLevel();
        item["bestScore"] = m_persistence.bestScore(i);
        item["bestTime"] = m_persistence.bestTime(i);
        result.push_back(item);
    }
    return result;
}

QVariantList GameController::buses() const
{
    QVariantList result;
    for (const Bus &bus : m_state.buses) {
        if (bus.status != BusStatus::Removed) {
            result.push_back(busToVariant(bus));
        }
    }
    return result;
}

QVariantList GameController::passengers() const
{
    QVariantList result;
    int visibleIndex = 0;
    for (const Passenger &passenger : m_state.passengers) {
        if (!passenger.boarded) {
            result.push_back(passengerToVariant(passenger, visibleIndex));
            ++visibleIndex;
        }
    }
    return result;
}

QVariantList GameController::platforms() const
{
    QVariantList result;
    for (const Platform &platform : m_state.platforms) {
        result.push_back(platformToVariant(platform));
    }
    return result;
}

QVariantList GameController::movableBusIds() const
{
    return m_movableBusIds;
}

void GameController::selectLevel(int index)
{
    if (index < 0 || index >= m_levelCatalog.size() || index > m_persistence.unlockedLevel()) {
        return;
    }

    m_levelIndex = index;
    m_loading = true;
    emit loadingChanged();
    emit stateChanged();

    m_levelWatcher.setFuture(QtConcurrent::run([catalog = m_levelCatalog, index]() {
        return catalog[index];
    }));
}

void GameController::restart()
{
    selectLevel(m_levelIndex);
}

void GameController::undo()
{
    if (m_history.isEmpty() || m_loading) {
        return;
    }

    const Snapshot snapshot = m_history.takeLast();
    ++m_actionSerial;
    m_state = snapshot.state;
    m_message = snapshot.message;
    refreshMovable();
    updateScore();
    emit stateChanged();
}

void GameController::tapBus(const QString &id)
{
    if (m_loading || won()) {
        return;
    }

    const int busIndex = busIndexById(id);
    const auto plan = Validation::validateMove(m_level.board, m_state.buses, m_state.platforms, m_state.passengers, busIndex);
    if (!plan.has_value()) {
        m_message = "Caminho bloqueado ou passageiros incompativeis.";
        emit stateChanged();
        return;
    }

    m_history.push_back({m_state, m_message});
    const int actionSerial = ++m_actionSerial;
    Bus &bus = m_state.buses[plan->busIndex];
    Platform &platform = m_state.platforms[plan->platformIndex];
    bus.status = BusStatus::Driving;
    bus.row = plan->targetRow;
    bus.col = plan->targetCol;
    platform.occupiedBy = bus.id;
    ++m_state.moves;
    m_message = QString("%1 segue para a plataforma %2.").arg(bus.id, platform.id);
    refreshMovable();
    updateScore();
    emit stateChanged();

    QTimer::singleShot(420, this, [this, busId = bus.id, count = plan->passengersToBoard, actionSerial]() {
        finishBoarding(busId, count, actionSerial);
    });
}

QVector<Level> GameController::createLevels()
{
    const QColor red("#ef4444");
    const QColor blue("#3b82f6");
    const QColor green("#22c55e");
    const QColor yellow("#f59e0b");
    const QColor purple("#a855f7");
    const QColor pink("#ec4899");
    const QColor teal("#14b8a6");
    const QColor orange("#f97316");

    QVector<Level> levels;

    Level one;
    one.id = "terminal-1";
    one.name = "Terminal 1";
    one.board = Board(8, 8);
    one.buses = {
        Bus("R1", 1, 0, 4, Direction::Right, red),
        Bus("B1", 3, 0, 6, Direction::Right, blue),
        Bus("G1", 5, 0, 8, Direction::Right, green),
        Bus("Y1", 7, 2, 4, Direction::Left, yellow),
        Bus("P1", 0, 4, 12, Direction::Down, purple)
    };
    one.platforms = {
        Platform("A", 1, 7, red),
        Platform("B", 3, 7, blue),
        Platform("C", 5, 7, green),
        Platform("D", 7, 0, yellow),
        Platform("E", 7, 4, purple)
    };
    appendPassengers(one.passengers, red, 4, "R");
    appendPassengers(one.passengers, blue, 6, "B");
    appendPassengers(one.passengers, green, 8, "G");
    appendPassengers(one.passengers, yellow, 4, "Y");
    appendPassengers(one.passengers, purple, 12, "P");
    levels.push_back(one);

    Level two;
    two.id = "terminal-2";
    two.name = "Terminal 2";
    two.board = Board(9, 9);
    two.buses = {
        Bus("R1", 1, 1, 8, Direction::Right, red),
        Bus("B1", 3, 0, 6, Direction::Right, blue),
        Bus("G1", 5, 2, 4, Direction::Right, green),
        Bus("Y1", 8, 5, 6, Direction::Left, yellow),
        Bus("T1", 7, 8, 8, Direction::Up, teal),
        Bus("O1", 0, 4, 12, Direction::Down, orange)
    };
    two.platforms = {
        Platform("A", 1, 8, red),
        Platform("B", 3, 8, blue),
        Platform("C", 5, 8, green),
        Platform("D", 8, 0, yellow),
        Platform("E", 0, 8, teal),
        Platform("F", 8, 4, orange)
    };
    appendPassengers(two.passengers, red, 8, "R");
    appendPassengers(two.passengers, blue, 6, "B");
    appendPassengers(two.passengers, green, 4, "G");
    appendPassengers(two.passengers, yellow, 6, "Y");
    appendPassengers(two.passengers, teal, 8, "T");
    appendPassengers(two.passengers, orange, 12, "O");
    levels.push_back(two);

    Level three;
    three.id = "terminal-3";
    three.name = "Terminal 3";
    three.board = Board(10, 10);
    three.buses = {
        Bus("R1", 1, 0, 4, Direction::Right, red),
        Bus("R2", 8, 8, 6, Direction::Left, red),
        Bus("B1", 3, 0, 8, Direction::Right, blue),
        Bus("G1", 5, 1, 12, Direction::Right, green),
        Bus("Y1", 9, 4, 4, Direction::Left, yellow),
        Bus("P1", 0, 6, 6, Direction::Down, pink),
        Bus("T1", 7, 9, 8, Direction::Up, teal),
        Bus("O1", 2, 9, 4, Direction::Left, orange)
    };
    three.platforms = {
        Platform("A", 1, 9, red),
        Platform("B", 8, 0, red),
        Platform("C", 3, 9, blue),
        Platform("D", 5, 9, green),
        Platform("E", 9, 0, yellow),
        Platform("F", 9, 6, pink),
        Platform("G", 0, 9, teal),
        Platform("H", 2, 0, orange)
    };
    appendPassengers(three.passengers, red, 10, "R");
    appendPassengers(three.passengers, blue, 8, "B");
    appendPassengers(three.passengers, green, 12, "G");
    appendPassengers(three.passengers, yellow, 4, "Y");
    appendPassengers(three.passengers, pink, 6, "P");
    appendPassengers(three.passengers, teal, 8, "T");
    appendPassengers(three.passengers, orange, 4, "O");
    levels.push_back(three);

    return levels;
}

QVariantMap GameController::busToVariant(const Bus &bus)
{
    QVariantMap item;
    item["id"] = bus.id;
    item["row"] = bus.row;
    item["col"] = bus.col;
    item["capacity"] = bus.capacity;
    item["occupied"] = bus.occupied;
    item["length"] = bus.length();
    item["color"] = colorName(bus.color);
    item["direction"] = directionName(bus.direction);
    item["status"] = statusName(bus.status);
    item["horizontal"] = bus.direction == Direction::Left || bus.direction == Direction::Right;
    item["reverse"] = bus.direction == Direction::Left || bus.direction == Direction::Up;
    return item;
}

QVariantMap GameController::passengerToVariant(const Passenger &passenger, int index)
{
    QVariantMap item;
    item["id"] = passenger.id;
    item["index"] = index;
    item["color"] = colorName(passenger.color);
    return item;
}

QVariantMap GameController::platformToVariant(const Platform &platform)
{
    QVariantMap item;
    item["id"] = platform.id;
    item["row"] = platform.row;
    item["col"] = platform.col;
    item["color"] = colorName(platform.color);
    item["occupiedBy"] = platform.occupiedBy;
    item["free"] = platform.isFree();
    return item;
}

QString GameController::colorName(const QColor &color)
{
    return color.name(QColor::HexRgb);
}

QString GameController::directionName(Direction direction)
{
    switch (direction) {
    case Direction::Up: return "up";
    case Direction::Right: return "right";
    case Direction::Down: return "down";
    case Direction::Left: return "left";
    }
    return "right";
}

QString GameController::statusName(BusStatus status)
{
    switch (status) {
    case BusStatus::Parked: return "parked";
    case BusStatus::Driving: return "driving";
    case BusStatus::Boarding: return "boarding";
    case BusStatus::Removed: return "removed";
    }
    return "parked";
}

void GameController::applyLevel(Level level, int index)
{
    ++m_actionSerial;
    m_level = level;
    m_levelIndex = index;
    m_state = {};
    m_state.buses = level.buses;
    m_state.passengers = level.passengers;
    m_state.platforms = level.platforms;
    m_history.clear();
    m_message = "Escolha um autocarro com caminho livre ate uma plataforma da mesma cor.";
    refreshMovable();
    updateScore();
    emit stateChanged();
    emit progressChanged();
}

void GameController::refreshMovable()
{
    m_movableBusIds.clear();
    QVector<QFuture<std::optional<Validation::MovePlan>>> futures;
    for (int i = 0; i < m_state.buses.size(); ++i) {
        futures.push_back(QtConcurrent::run([this, i]() {
            return Validation::validateMove(m_level.board, m_state.buses, m_state.platforms, m_state.passengers, i);
        }));
    }
    for (int i = 0; i < futures.size(); ++i) {
        if (futures[i].result().has_value()) {
            m_movableBusIds.push_back(m_state.buses[i].id);
        }
    }
}

void GameController::updateScore()
{
    const int boarded = int(std::count_if(m_state.passengers.cbegin(), m_state.passengers.cend(), [](const Passenger &passenger) {
        return passenger.boarded;
    }));
    m_state.score = Validation::calculateScore(boarded, m_state.moves, m_state.elapsedSeconds);
}

void GameController::finishBoarding(QString busId, int passengersToBoard, int actionSerial)
{
    if (actionSerial != m_actionSerial) {
        return;
    }

    const int busIndex = busIndexById(busId);
    if (busIndex < 0 || m_state.buses[busIndex].status == BusStatus::Removed) {
        return;
    }

    Bus &bus = m_state.buses[busIndex];
    bus.status = BusStatus::Boarding;
    int boarded = 0;
    for (Passenger &passenger : m_state.passengers) {
        if (!passenger.boarded && passenger.color == bus.color && boarded < passengersToBoard) {
            passenger.boarded = true;
            ++boarded;
        }
    }
    bus.occupied = boarded;
    m_message = QString("%1 embarcou %2 passageiro(s).").arg(bus.id).arg(boarded);
    updateScore();
    emit stateChanged();

    QTimer::singleShot(380, this, [this, busId, actionSerial]() {
        removeBus(busId, actionSerial);
    });
}

void GameController::removeBus(QString busId, int actionSerial)
{
    if (actionSerial != m_actionSerial) {
        return;
    }

    const int busIndex = busIndexById(busId);
    if (busIndex < 0) {
        return;
    }

    for (Platform &platform : m_state.platforms) {
        if (platform.occupiedBy == busId) {
            platform.occupiedBy.clear();
        }
    }

    Bus &bus = m_state.buses[busIndex];
    bus.status = BusStatus::Driving;
    const Cell step = bus.step();
    while (m_level.board.contains(bus.row, bus.col)) {
        bus.row += step.row;
        bus.col += step.col;
    }
    m_message = QString("%1 esta a sair do terminal.").arg(busId);
    emit stateChanged();

    QTimer::singleShot(360, this, [this, busId, actionSerial]() {
        if (actionSerial != m_actionSerial) {
            return;
        }
        const int index = busIndexById(busId);
        if (index < 0) {
            return;
        }
        m_state.buses[index].status = BusStatus::Removed;
        m_message = QString("%1 saiu do terminal.").arg(busId);
        refreshMovable();
        updateScore();
        completeLevelIfNeeded();
        emit stateChanged();
    });
}
void GameController::completeLevelIfNeeded()
{
    if (!won()) {
        return;
    }

    m_message = "Nivel concluido.";

    const int maxLevel =
        static_cast<int>(m_levelCatalog.size()) - 1;

    m_persistence.setUnlockedLevel(
        std::min(m_levelIndex + 1, maxLevel)
    );

    m_persistence.setBestScore(m_levelIndex, m_state.score);
    m_persistence.setBestTime(m_levelIndex, m_state.elapsedSeconds);

    emit progressChanged();
}
int GameController::busIndexById(const QString &id) const
{
    for (int i = 0; i < m_state.buses.size(); ++i) {
        if (m_state.buses[i].id == id) {
            return i;
        }
    }
    return -1;
}
