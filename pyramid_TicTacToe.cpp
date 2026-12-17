#include <iostream>
#include "pyramid_TicTacToe.h"
#include <memory>
#include <array>
#include <optional>
#include <vector>
#include <string>
#include <limits>

using namespace std;

PyramidBoard::PyramidBoard() : bgf::Board<char>(3, 5, ' ') {
}

bool PyramidBoard::has_three(char symbol) const {
    if (board[1][1] == symbol &&
        board[1][2] == symbol &&
        board[1][3] == symbol)
        return true;

    for (int c = 0; c < 3; c++) {
        if (board[2][c] == symbol &&
            board[2][c + 1] == symbol &&
            board[2][c + 2] == symbol)
            return true;
    }

    if (board[0][2] == symbol &&
        board[1][2] == symbol &&
        board[2][2] == symbol)
        return true;

    if (board[0][2] == symbol &&
        board[1][1] == symbol &&
        board[2][0] == symbol)
        return true;

    if (board[0][2] == symbol &&
        board[1][3] == symbol &&
        board[2][4] == symbol)
        return true;

    return false;
}

bool PyramidBoard::has_won(char symbol) const {
    return has_three(symbol);
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();

    char symbol = move.get_symbol();

    if (!in_bounds(r, c))
        return false;
        
    bool validPosition =
        (r == 0 && c == 2) ||
        (r == 1 && c >= 1 && c <= 3) ||
        (r == 2);

    if (!validPosition)
        return false;

    if (board[r][c] != ' ')
        return false;

    board[r][c] = symbol;
    n_moves++;

    return true;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    return has_three(player.get_symbol());
}

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
    return get_valid_moves(player.get_symbol()).empty() &&
           get_valid_moves(
               player.get_symbol() == 'X' ? 'O' : 'X'
           ).empty();
}

vector<bgf::Move<char>>
PyramidBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 5; c++) {
            bool validPosition =
                (r == 0 && c == 2) ||
                (r == 1 && c >= 1 && c <= 3) ||
                (r == 2);

            if (validPosition && board[r][c] == ' ') {
                moves.emplace_back(r, c, symbol);
            }
        }
    }

    return moves;
}

PyramidSmartAI::PyramidSmartAI(string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

optional<bgf::Move<char>> PyramidSmartAI::choose_move() {
    const PyramidBoard* currentBoard =
        dynamic_cast<const PyramidBoard*>(get_board_ptr());

    if (currentBoard == nullptr)
        return nullopt;

    char mySymbol = get_symbol();

    char opponentSymbol = (mySymbol == 'X') ? 'O' : 'X';

    auto moves = currentBoard->get_valid_moves(mySymbol);

    if (moves.empty())
        return nullopt;

    for (const auto& move : moves) {
        PyramidBoard testBoard = *currentBoard;

        testBoard.update_board(move);

        if (testBoard.has_won(mySymbol))
            return move;
    }

    for (const auto& move : moves) {
        PyramidBoard testBoard = *currentBoard;

        testBoard.update_board(move);

        auto opponentMoves =
            testBoard.get_valid_moves(opponentSymbol);

        bool opponentCanWin = false;

        for (const auto& opponentMove : opponentMoves) {
            PyramidBoard anotherBoard = testBoard;

            anotherBoard.update_board(opponentMove);

            if (anotherBoard.has_won(opponentSymbol)) {
                opponentCanWin = true;
                break;
            }
        }

        if (!opponentCanWin)
            return move;
    }

    return moves[0];
}

PyramidConsoleUI::PyramidConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

array<shared_ptr<bgf::Player<char>>, 2>
PyramidConsoleUI::setup_players() {
    array<shared_ptr<bgf::Player<char>>, 2> players;

    for (int i = 0; i < 2; i++) {
        string name =
            prompt_player_name("Player " + to_string(i + 1));

        bgf::PlayerType type =
            prompt_player_type("Player " + to_string(i + 1));

        char symbol = (i == 0) ? 'X' : 'O';

        if (type == bgf::PlayerType::HUMAN) {
            players[i] =
                make_shared<bgf::Player<char>>(
                    name, symbol, bgf::PlayerType::HUMAN
                );
        }

        else if (type == bgf::PlayerType::RANDOM) {
            players[i] =
                make_shared<bgf::RandomPlayer<char>>(
                    name, symbol
                );
        }

        else {
            players[i] =
                make_shared<PyramidSmartAI>(
                    name, symbol
                );
        }
    }

    return players;
}

optional<bgf::Move<char>>
PyramidConsoleUI::get_human_move(
    const bgf::Player<char>& player) {

    int row, col;

    while (true) {
        cout << player.get_name()
             << " (" << player.get_symbol() << ")\n";

        cout << "Enter row and column: ";

        if (!(cin >> row >> col)) {
            if (cin.eof())
                return nullopt;

            cout << "Invalid input! Enter numbers only.\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            continue;
        }

        if (row < 0 || row >= 3 || col < 0 || col >= 5) {
            cout << "Invalid position! Try again.\n";
            continue;
        }

        bool validPosition =
            (row == 0 && col == 2) ||
            (row == 1 && col >= 1 && col <= 3) ||
            (row == 2);

        if (!validPosition) {
            cout << "Invalid position! Try again.\n";
            continue;
        }

        return bgf::Move<char>(
            row,
            col,
            player.get_symbol()
        );
    }
}
