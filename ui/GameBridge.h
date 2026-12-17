#pragma once
// GameBridge: the ONLY connection between the QML screens and the C++ game classes.
// It owns a bgf::GameEngine and exposes simple properties/signals to QML.
// The framework and the game rules are NOT changed - we only call submit_move() / step_ai().

#include <QObject>
#include <QString>
#include <QVariantList>
#include <QVector>
#include <memory>

#include "../BoardGame_Framework.h"

class SUSBoard;

class GameBridge : public QObject {
    Q_OBJECT
    Q_PROPERTY(int gameId READ gameId NOTIFY changed)
    Q_PROPERTY(int rows READ rows NOTIFY changed)
    Q_PROPERTY(int cols READ cols NOTIFY changed)
    Q_PROPERTY(QVariantList cells READ cells NOTIFY changed)
    Q_PROPERTY(QVariantList played READ played NOTIFY changed)
    Q_PROPERTY(QVariantList numberStates READ numberStates NOTIFY changed)
    Q_PROPERTY(QVariantList hidden READ hidden NOTIFY changed)          // squares that are not part of the board (Pyramid, Diamond)
    Q_PROPERTY(int selectedIndex READ selectedIndex NOTIFY changed)     // 4x4 game: the piece you picked
    Q_PROPERTY(int lastIndex READ lastIndex NOTIFY changed)
    Q_PROPERTY(int currentPlayer READ currentPlayer NOTIFY changed)
    Q_PROPERTY(QString currentSymbol READ currentSymbol NOTIFY changed)
    Q_PROPERTY(bool gameOver READ gameOver NOTIFY changed)
    Q_PROPERTY(int result READ result NOTIFY changed)      // 0 playing, 1 player1 won, 2 player2 won, 3 draw
    Q_PROPERTY(bool busy READ busy NOTIFY changed)         // computer is "thinking"
    Q_PROPERTY(bool humanTurn READ humanTurn NOTIFY changed)
    Q_PROPERTY(QString name1 READ name1 NOTIFY changed)
    Q_PROPERTY(QString name2 READ name2 NOTIFY changed)
    Q_PROPERTY(int type1 READ type1 NOTIFY changed)        // 0 human, 1 random, 2 smart
    Q_PROPERTY(int type2 READ type2 NOTIFY changed)
    Q_PROPERTY(int score1 READ score1 NOTIFY changed)      // SUS only
    Q_PROPERTY(int score2 READ score2 NOTIFY changed)

public:
    explicit GameBridge(QObject* parent = nullptr);

    // ---- called from QML ----
    Q_INVOKABLE void startGame(int gameId, const QString& name1, int type1,
                               const QString& name2, int type2);
    Q_INVOKABLE void restart();
    Q_INVOKABLE void leave();
    Q_INVOKABLE void clickCell(int index);               // X-O, Memory, Four in a Row, SUS
    Q_INVOKABLE void placeNumber(int index, int number); // Numerical
    Q_INVOKABLE void placeLetter(int index, const QString& letter); // Word X-O
    // Games that have a SmartPlayer class: all except Numerical (1), Memory (2) and Infinity (11)
    Q_INVOKABLE bool smartAvailable(int gameId) const { return gameId != 1 && gameId != 2 && gameId != 11; }

    // ---- getters ----
    int gameId() const { return gameId_; }
    int rows() const { return rows_; }
    int cols() const { return cols_; }
    QVariantList cells() const { return cells_; }
    QVariantList played() const { return played_; }
    QVariantList numberStates() const { return numberStates_; }
    QVariantList hidden() const { return hidden_; }
    int selectedIndex() const { return selected_; }
    int lastIndex() const { return lastIndex_; }
    int currentPlayer() const { return turn_; }
    QString currentSymbol() const;
    bool gameOver() const { return over_; }
    int result() const { return result_; }
    bool busy() const { return busy_; }
    bool humanTurn() const;
    QString name1() const { return name1_; }
    QString name2() const { return name2_; }
    int type1() const { return types_[0]; }
    int type2() const { return types_[1]; }
    int score1() const { return score1_; }
    int score2() const { return score2_; }

signals:
    void changed();
    void started();
    void moved(int who, bool byAI);
    void rejected(int who);   // illegal move (e.g. full column)
    void wasted(int who);     // Memory game: played on an already-used cell
    void finished(int result);

private:
    void refresh();
    QVector<int> snapshotReal() const;
    bool applyHumanMove(int row, int col, int number, int fromIndex = -1, char letter = 0);
    void clickSliding(int index);
    void aiStep();
    void scheduleAI();
    void afterMove(int mover, bool ok, bool byAI, const QVector<int>& before);

    std::shared_ptr<bgf::GameEngine<char>> engC_;
    std::shared_ptr<bgf::GameEngine<int>> engI_;
    std::shared_ptr<SUSBoard> sus_;

    int gameId_ = 0, rows_ = 3, cols_ = 3, selected_ = -1;
    int turn_ = 0, result_ = 0, lastIndex_ = -1, gen_ = 0;
    int score1_ = 0, score2_ = 0;
    int types_[2] = {0, 0};
    bool over_ = false, busy_ = false;
    QString name1_, name2_;
    QVariantList cells_, played_, numberStates_, hidden_;
};
