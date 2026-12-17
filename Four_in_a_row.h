#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

class FIARBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

public:
    FIARBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};


class FIARSmartPlayer : public bgf::Player<char> {
private:
    static constexpr int DEPTH = 6;          // how many moves ahead the AI thinks
    static constexpr int WIN_SCORE = 100000;
    static constexpr int INF = 1000000;

    bgf::Player<char> me_player;             // used to ask the board "did I win?"
    bgf::Player<char> opp_player;            // ... and "did the opponent win?"

    int evaluate(const FIARBoard& board) const;
    int minimax(const FIARBoard& board, int depth, int alpha, int beta) const;

public:
    FIARSmartPlayer(const std::string& name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};


class FIARConsoleUI : public bgf::ConsoleUI<char> {
public:
    FIARConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};