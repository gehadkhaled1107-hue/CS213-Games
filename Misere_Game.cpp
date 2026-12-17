#include "Misere_Game.h"
#include <iostream>
#include <limits>
#include <algorithm>

using namespace std;

MisereBoard::MisereBoard() : bgf::Board<char>(3, 3, ' ') {}

bool MisereBoard::has_line(char s) const {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s)
            return true;

        if (board[0][i] == s && board[1][i] == s && board[2][i] == s)
            return true;
    }

    if (board[0][0] == s && board[1][1] == s && board[2][2] == s)
        return true;

    if (board[0][2] == s && board[1][1] == s && board[2][0] == s)
        return true;

    return false;
}

bool MisereBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != ' ')
        return false;

    board[x][y] = move.get_symbol();
    n_moves++;

    return true;
}

bool MisereBoard::is_win(const bgf::Player<char>& player) const {
    return false;
}

bool MisereBoard::is_lose(const bgf::Player<char>& player) const {
    return has_line(player.get_symbol());
}

bool MisereBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !has_line('X') && !has_line('O');
}

vector<bgf::Move<char>> MisereBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ')
                moves.emplace_back(i, j, symbol);
        }
    }

    return moves;
}

MisereSmartAI::MisereSmartAI(string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

bool MisereSmartAI::has_line(array<array<char, 3>, 3> b, char s) {
    for (int i = 0; i < 3; i++) {
        if (b[i][0] == s && b[i][1] == s && b[i][2] == s)
            return true;

        if (b[0][i] == s && b[1][i] == s && b[2][i] == s)
            return true;
    }

    return (b[0][0] == s && b[1][1] == s && b[2][2] == s) ||
           (b[0][2] == s && b[1][1] == s && b[2][0] == s);
}

int MisereSmartAI::minimax(array<array<char, 3>, 3> b,
                           char turn, char ai, int depth) {
    char last = (turn == 'X') ? 'O' : 'X';

    if (has_line(b, last))
        return (last == ai) ? -10 + depth : 10 - depth;

    bool full = true;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (b[i][j] == ' ')
                full = false;
        }
    }

    if (full)
        return 0;

    int best = (turn == ai) ? -100 : 100;
    char next = (turn == 'X') ? 'O' : 'X';

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (b[i][j] == ' ') {
                b[i][j] = turn;

                int score = minimax(b, next, ai, depth + 1);

                b[i][j] = ' ';

                if (turn == ai)
                    best = max(best, score);
                else
                    best = min(best, score);
            }
        }
    }

    return best;
}

optional<bgf::Move<char>> MisereSmartAI::choose_move() {
    auto board = dynamic_cast<const MisereBoard*>(this->get_board_ptr());

    if (!board)
        return nullopt;

    array<array<char, 3>, 3> b{};
    const auto& matrix = board->get_board_matrix();

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            b[i][j] = matrix[i][j];
        }
    }

    int bestScore = -100;
    optional<bgf::Move<char>> bestMove;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (b[i][j] == ' ') {
                auto temp = b;
                temp[i][j] = symbol;

                char next = (symbol == 'X') ? 'O' : 'X';
                int score = minimax(temp, next, symbol, 1);

                if (score > bestScore) {
                    bestScore = score;
                    bestMove = bgf::Move<char>(i, j, symbol);
                }
            }
        }
    }

    return bestMove;
}

MisereConsoleUI::MisereConsoleUI() : bgf::ConsoleUI<char>(3) {}

array<shared_ptr<bgf::Player<char>>, 2>
MisereConsoleUI::setup_players() {
    array<shared_ptr<bgf::Player<char>>, 2> players;

    for (int i = 0; i < 2; i++) {
        char symbol = (i == 0) ? 'X' : 'O';

        string name = prompt_player_name("Player " + to_string(i + 1));
        bgf::PlayerType type = prompt_player_type("Player " + to_string(i + 1));

        if (type == bgf::PlayerType::HUMAN) {
            players[i] = make_shared<bgf::Player<char>>(
                name, symbol, bgf::PlayerType::HUMAN);
        }
        else if (type == bgf::PlayerType::RANDOM) {
            players[i] = make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        else {
            players[i] = make_shared<MisereSmartAI>(name, symbol);
        }
    }

    return players;
}

optional<bgf::Move<char>>
MisereConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;

    cout << player.get_name() << " (" << player.get_symbol()
         << "), enter row and column: ";

    while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Invalid input. Enter row and column from 0 to 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}