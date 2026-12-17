#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <vector>
#include <string>

class Game7Board : public bgf::Board<char> {
private:
    bool has_three(char symbol) const;

public:
    Game7Board();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    bool has_won(char symbol) const;
};

class Game7SmartAI : public bgf::Player<char> {
public:
    Game7SmartAI(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

class Game7ConsoleUI : public bgf::ConsoleUI<char> {
public:
    Game7ConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
        setup_players() override;

    std::optional<bgf::Move<char>>
        get_human_move(const bgf::Player<char>& player) override;
};