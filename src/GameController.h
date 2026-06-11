#pragma once

#include "GameState.h"
#include "Level.h"
#include "Persistence.h"
#include "Validation.h"

#include <QFutureWatcher>
#include <QObject>
#include <QTimer>
#include <QVariantList>
#include <QVariantMap>

class GameController : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool loading READ loading NOTIFY loadingChanged)
    Q_PROPERTY(int boardRows READ boardRows NOTIFY stateChanged)
    Q_PROPERTY(int boardCols READ boardCols NOTIFY stateChanged)
    Q_PROPERTY(int levelIndex READ levelIndex NOTIFY stateChanged)
    Q_PROPERTY(int unlockedLevel READ unlockedLevel NOTIFY progressChanged)
    Q_PROPERTY(int moves READ moves NOTIFY stateChanged)
    Q_PROPERTY(int elapsedSeconds READ elapsedSeconds NOTIFY stateChanged)
    Q_PROPERTY(int score READ score NOTIFY stateChanged)
    Q_PROPERTY(int bestScore READ bestScore NOTIFY progressChanged)
    Q_PROPERTY(int bestTime READ bestTime NOTIFY progressChanged)
    Q_PROPERTY(bool won READ won NOTIFY stateChanged)
    Q_PROPERTY(bool lost READ lost NOTIFY stateChanged)
    Q_PROPERTY(QString message READ message NOTIFY stateChanged)
    Q_PROPERTY(QVariantList levels READ levels NOTIFY progressChanged)
    Q_PROPERTY(QVariantList buses READ buses NOTIFY stateChanged)
    Q_PROPERTY(QVariantList passengers READ passengers NOTIFY stateChanged)
    Q_PROPERTY(QVariantList platforms READ platforms NOTIFY stateChanged)
    Q_PROPERTY(QVariantList movableBusIds READ movableBusIds NOTIFY stateChanged)

public:
    explicit GameController(QObject *parent = nullptr);

    bool loading() const;
    int boardRows() const;
    int boardCols() const;
    int levelIndex() const;
    int unlockedLevel() const;
    int moves() const;
    int elapsedSeconds() const;
    int score() const;
    int bestScore() const;
    int bestTime() const;
    bool won() const;
    bool lost() const;
    QString message() const;
    QVariantList levels() const;
    QVariantList buses() const;
    QVariantList passengers() const;
    QVariantList platforms() const;
    QVariantList movableBusIds() const;

    Q_INVOKABLE void selectLevel(int index);
    Q_INVOKABLE void restart();
    Q_INVOKABLE void undo();
    Q_INVOKABLE void tapBus(const QString &id);

signals:
    void loadingChanged();
    void stateChanged();
    void progressChanged();

private:
    struct Snapshot {
        GameState state;
        QString message;
    };

    static QVector<Level> createLevels();
    static QVariantMap busToVariant(const Bus &bus);
    static QVariantMap passengerToVariant(const Passenger &passenger, int index);
    static QVariantMap platformToVariant(const Platform &platform);
    static QString colorName(const QColor &color);
    static QString directionName(Direction direction);
    static QString statusName(BusStatus status);

    void applyLevel(Level level, int index);
    void refreshMovable();
    void updateScore();
    void finishBoarding(QString busId, int passengersToBoard, int actionSerial);
    void removeBus(QString busId, int actionSerial);
    void completeLevelIfNeeded();
    int busIndexById(const QString &id) const;

    Persistence m_persistence;
    QVector<Level> m_levelCatalog;
    Level m_level;
    GameState m_state;
    QVector<Snapshot> m_history;
    QVariantList m_movableBusIds;
    QFutureWatcher<Level> m_levelWatcher;
    QTimer m_elapsedTimer;
    bool m_loading = false;
    int m_levelIndex = 0;
    int m_actionSerial = 0;
    QString m_message;
};
