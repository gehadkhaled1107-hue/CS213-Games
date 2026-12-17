#include "GameBridge.h"

#include "../XO_Game.h"
#include "../Numerical.h"
#include "../Memory.h"
#include "../Four_in_a_row.h"
#include "../SUS.h"
#include "../Misere_Game.h"
#include "../pyramid_TicTacToe.h"
#include "../Diamond_TicTacToe.h"
#include "../XO_5x5_Tic_Tac_Toe.h"
#include "../4-4_TicTacToe.h"
#include "../Word_Tic_Tac_Toe.h"
#include "../Infinity_Tic_Tac_Toe.h"

#include <QCoreApplication>
#include <QDir>
#include <QTimer>

namespace {

// type: 0 = human, 1 = random computer, 2 = smart computer (SmartPlayer class of that game)
template <class SmartPlayer>
std::shared_ptr<bgf::Player<char>> makeCharPlayer(const std::string& name, char sym, int type) {
    if (type == 1) return std::make_shared<bgf::RandomPlayer<char>>(name, sym);
    if (type == 2) return std::make_shared<SmartPlayer>(name, sym);
    return std::make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN);
}

std::shared_ptr<bgf::Player<int>> makeIntPlayer(const std::string& name, int sym, int type) {
    if (type == 0) return std::make_shared<bgf::Player<int>>(name, sym, bgf::PlayerType::HUMAN);
    return std::make_shared<bgf::RandomPlayer<int>>(name, sym);
}

// Every X/O style game is built the same way: a board + two players (human / random / smart).
template <class Board, class SmartPlayer>
std::shared_ptr<bgf::GameEngine<char>> makeEngine(std::shared_ptr<Board> board,
                                                  const std::string& a, char symA, int typeA,
                                                  const std::string& b, char symB, int typeB) {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players = {
        makeCharPlayer<SmartPlayer>(a, symA, typeA), makeCharPlayer<SmartPlayer>(b, symB, typeB)};
    return std::make_shared<bgf::GameEngine<char>>(board, players);
}

} // namespace

GameBridge::GameBridge(QObject* parent) : QObject(parent) {}

QString GameBridge::currentSymbol() const {
    if (!engC_ || gameId_ == 10) return QString();   // Numerical and Word X-O have no fixed symbol
    return QString(QChar(engC_->get_current_player().get_symbol()));
}

bool GameBridge::humanTurn() const {
    return (engC_ || engI_) && !over_ && !busy_ && types_[turn_] == 0;
}

void GameBridge::startGame(int gameId, const QString& n1, int t1, const QString& n2, int t2) {
    ++gen_; // cancels any computer move that was waiting on a timer
    gameId_ = gameId;
    name1_ = n1.isEmpty() ? QStringLiteral("Player 1") : n1;
    name2_ = n2.isEmpty() ? QStringLiteral("Player 2") : n2;
    types_[0] = t1; types_[1] = t2;
    engC_.reset(); engI_.reset(); sus_.reset();

    const std::string a = name1_.toStdString(), b = name2_.toStdString();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> pc;

    switch (gameId_) {
    case 0: {
        auto board = std::make_shared<XOBoard>();
        pc = {makeCharPlayer<XOMinimaxPlayer>(a, 'X', t1), makeCharPlayer<XOMinimaxPlayer>(b, 'O', t2)};
        engC_ = std::make_shared<bgf::GameEngine<char>>(board, pc);
        rows_ = 3; cols_ = 3; break;
    }
    case 1: {
        auto board = std::make_shared<numerical_board>();
        std::array<std::shared_ptr<bgf::Player<int>>, 2> pi = {makeIntPlayer(a, 1, t1), makeIntPlayer(b, 2, t2)};
        engI_ = std::make_shared<bgf::GameEngine<int>>(board, pi);
        rows_ = 3; cols_ = 3; break;
    }
    case 2: {
        auto board = std::make_shared<MemoryBoard>();
        pc = {makeCharPlayer<bgf::RandomPlayer<char>>(a, 'X', t1), makeCharPlayer<bgf::RandomPlayer<char>>(b, 'O', t2)};
        engC_ = std::make_shared<bgf::GameEngine<char>>(board, pc);
        rows_ = 3; cols_ = 3; break;
    }
    case 3: {
        auto board = std::make_shared<FIARBoard>();
        pc = {makeCharPlayer<FIARSmartPlayer>(a, 'X', t1), makeCharPlayer<FIARSmartPlayer>(b, 'O', t2)};
        engC_ = std::make_shared<bgf::GameEngine<char>>(board, pc);
        rows_ = 6; cols_ = 7; break;
    }
    case 5:
        engC_ = makeEngine<MisereBoard, MisereSmartAI>(std::make_shared<MisereBoard>(), a, 'X', t1, b, 'O', t2);
        rows_ = 3; cols_ = 3; break;
    case 6:
        engC_ = makeEngine<PyramidBoard, PyramidSmartAI>(std::make_shared<PyramidBoard>(), a, 'X', t1, b, 'O', t2);
        rows_ = 3; cols_ = 5; break;
    case 7:
        engC_ = makeEngine<DiamondBoard, DiamondAIPlayer>(std::make_shared<DiamondBoard>(), a, 'X', t1, b, 'O', t2);
        rows_ = 5; cols_ = 5; break;
    case 8:
        engC_ = makeEngine<XO_5x5_board, XO_5x5_MinimaxPlayer>(std::make_shared<XO_5x5_board>(), a, 'X', t1, b, 'O', t2);
        rows_ = 5; cols_ = 5; break;
    case 9:
        engC_ = makeEngine<Game7Board, Game7SmartAI>(std::make_shared<Game7Board>(), a, 'X', t1, b, 'O', t2);
        rows_ = 4; cols_ = 4; break;
    case 10:
        // the Word board reads "dic.txt" from the current folder, so go to the folder of the program first
        QDir::setCurrent(QCoreApplication::applicationDirPath());
        try {
            engC_ = makeEngine<Word_board, Word_MinimaxPlayer>(std::make_shared<Word_board>(), a, '1', t1, b, '2', t2);
        } catch (const std::exception& e) {
            qWarning("Word X-O: %s (dic.txt must be next to the program)", e.what());
        }
        rows_ = 3; cols_ = 3; break;
    case 11:
        engC_ = makeEngine<Infinity_board, bgf::RandomPlayer<char>>(std::make_shared<Infinity_board>(), a, 'X', t1, b, 'O', t2);
        rows_ = 3; cols_ = 3; break;
    default: {
        sus_ = std::make_shared<SUSBoard>();
        pc = {makeCharPlayer<SUSSmartPlayer>(a, 'S', t1), makeCharPlayer<SUSSmartPlayer>(b, 'U', t2)};
        engC_ = std::make_shared<bgf::GameEngine<char>>(sus_, pc);
        gameId_ = 4; rows_ = 3; cols_ = 3; break;
    }
    }

    if (!engC_ && !engI_) return;   // the game could not be created (Word X-O without dic.txt)

    turn_ = 0; over_ = false; busy_ = false; result_ = 0; lastIndex_ = -1; selected_ = -1;
    // Pyramid / Diamond: squares that are not part of the board = squares that are never a valid move
    hidden_.clear();
    for (int i = 0; i < rows_ * cols_; ++i) hidden_.append(false);
    if (gameId_ == 6 || gameId_ == 7) {
        for (int i = 0; i < rows_ * cols_; ++i) hidden_[i] = true;
        for (const auto& mv : engC_->get_board().get_valid_moves('X'))
            hidden_[mv.get_x() * cols_ + mv.get_y()] = false;
    }
    played_.clear();
    for (int i = 0; i < rows_ * cols_; ++i) played_.append(false);
    refresh();
    emit changed();
    emit started();
    if (types_[0] != 0) scheduleAI();
}

void GameBridge::restart() { startGame(gameId_, name1_, types_[0], name2_, types_[1]); }

void GameBridge::leave() {
    ++gen_;
    busy_ = false;
}

QVector<int> GameBridge::snapshotReal() const {
    QVector<int> out;
    if (engI_) {
        for (auto& r : engI_->get_board().get_board_matrix()) for (int v : r) out.append(v);
    } else if (engC_) {
        for (auto& r : engC_->get_board().get_board_matrix()) for (char v : r) out.append(v == '\0' ? ' ' : v);
    }
    return out;
}

void GameBridge::refresh() {
    cells_.clear();
    numberStates_.clear();
    if (engI_) {
        for (auto& r : engI_->get_board().get_display_matrix())
            for (int v : r) cells_.append(v == 0 ? QString() : QString::number(v));
        // The board itself knows which numbers the current player may use: get_valid_moves()
        bool used[10] = {false}, playable[10] = {false};
        for (int v : snapshotReal()) if (v >= 1 && v <= 9) used[v] = true;
        for (const auto& mv : engI_->get_board().get_valid_moves(0)) playable[mv.get_symbol()] = true;
        for (int n = 1; n <= 9; ++n)
            numberStates_.append(used[n] ? 1 : (playable[n] ? 0 : 2)); // 0 playable, 1 used, 2 other player's
    } else if (engC_) {
        for (auto& r : engC_->get_board().get_display_matrix())
            for (char c : r) cells_.append((c == ' ' || c == '\0' || c == '#') ? QString() : QString(QChar(c)));
    }
    if (sus_) { score1_ = sus_->get_score('S'); score2_ = sus_->get_score('U'); }
}

// ---------- moves ----------

void GameBridge::clickCell(int index) {
    if (gameId_ == 1 || gameId_ == 10 || !humanTurn()) return;
    if (index < 0 || index >= hidden_.size() || hidden_[index].toBool()) return;   // not a real square
    if (gameId_ == 9) { clickSliding(index); return; }
    applyHumanMove(index / cols_, index % cols_, 0);
}

// 4x4 game: the first click chooses one of your pieces, the second click chooses the empty square next to it
void GameBridge::clickSliding(int index) {
    const char mine = engC_->get_current_player().get_symbol();
    const QVector<int> board = snapshotReal();
    if (board[index] == mine) { selected_ = index; emit changed(); return; }
    if (selected_ < 0) return;
    const int from = selected_;
    selected_ = -1;
    applyHumanMove(index / cols_, index % cols_, 0, from);
}

void GameBridge::placeLetter(int index, const QString& letter) {
    if (gameId_ != 10 || !humanTurn() || letter.size() != 1) return;
    applyHumanMove(index / cols_, index % cols_, 0, -1, letter.at(0).toLatin1());
}

void GameBridge::placeNumber(int index, int number) {
    if (gameId_ != 1 || !humanTurn()) return;
    applyHumanMove(index / cols_, index % cols_, number);
}

bool GameBridge::applyHumanMove(int row, int col, int number, int fromIndex, char letter) {
    const int mover = turn_;
    const QVector<int> before = snapshotReal();
    bool ok = false;
    if (engI_) {
        ok = engI_->submit_move(bgf::Move<int>(row, col, number));
    } else {
        char sym = letter != 0 ? letter : engC_->get_current_player().get_symbol();  // Word X-O: the letter is the symbol
        int r = (gameId_ == 3) ? 0 : row; // Four in a Row only needs the column
        if (fromIndex >= 0)               // 4x4 game: a move has a start square and an end square
            ok = engC_->submit_move(bgf::Move<char>(r, col, sym, fromIndex / cols_, fromIndex % cols_));
        else
            ok = engC_->submit_move(bgf::Move<char>(r, col, sym));
    }
    afterMove(mover, ok, false, before);
    return ok;
}

void GameBridge::scheduleAI() {
    if (over_) return;
    busy_ = true;
    emit changed();
    const int g = gen_;
    QTimer::singleShot(850, this, [this, g]() { if (g == gen_) aiStep(); });
}

void GameBridge::aiStep() {
    if (over_) return;
    const int mover = turn_;
    const QVector<int> before = snapshotReal();
    bool ok = engI_ ? engI_->step_ai() : engC_->step_ai();
    afterMove(mover, ok, true, before);
}

void GameBridge::afterMove(int mover, bool ok, bool byAI, const QVector<int>& before) {
    busy_ = false;
    if (!ok) { emit rejected(mover); emit changed(); return; }

    const QVector<int> after = snapshotReal();
    // the square where something new appeared (a piece may also disappear: 4x4 and Infinity)
    int landed = -1;
    for (int i = 0; i < after.size() && i < before.size(); ++i) {
        if (after[i] == before[i]) continue;
        if (landed < 0) landed = i;
        if (after[i] != 0 && after[i] != ' ') { landed = i; break; }
    }
    selected_ = -1;

    bool wastedTurn = false;
    if (gameId_ == 2) { // Memory: the engine accepts a click on a used cell, but nothing changes
        if (landed < 0) wastedTurn = true;
        else played_[landed] = true;
    }
    lastIndex_ = landed;

    bgf::GameStatus st = engI_ ? engI_->get_status() : engC_->get_status();
    if (st == bgf::GameStatus::IN_PROGRESS) {
        turn_ = 1 - turn_;
    } else {
        over_ = true;
        if (st == bgf::GameStatus::WIN) result_ = (mover == 0) ? 1 : 2;
        else if (st == bgf::GameStatus::LOSE) result_ = (mover == 0) ? 2 : 1;
        else result_ = 3;
    }

    refresh();
    emit changed();
    emit moved(mover, byAI);
    if (wastedTurn) emit wasted(mover);
    if (over_) { emit finished(result_); return; }
    if (types_[turn_] != 0) scheduleAI();
}
