#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

enum class Line {
    ROW_0,
    ROW_1,
    ROW_2,
    COL_0,
    COL_1,
    COL_2,
    MAIN_DIAGONAL,
    SECONDARY_DIAGONAL
};

class SUSBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    int score_s = 0;
    int score_u = 0;
    std::vector<bool>counted_lines;

public:
    SUSBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    int get_score(const char& symbol) const;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override; // AI , Random
    std::unique_ptr<bgf::Board<char>> clone() const override;
};



class SUSSmartPlayer : public bgf::Player<char> {
private:
    int minimax(const SUSBoard& board) const;

public:
    SUSSmartPlayer(const std::string& name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};




class SUSConsoleUI : public bgf::ConsoleUI<char> {
public:
    SUSConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
