#include <iostream>
#include "4-4_TicTacToe.h"
#include <limits>

Game7Board::Game7Board() : bgf::Board<char>(4, 4, ' ') {
    board[0] = {'O', 'X', 'O', 'X'};
    board[3] = {'X', 'O', 'X', 'O'};
}

bool Game7Board::has_three(char symbol) const {
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 2; c++) {
            if (board[r][c] == symbol &&
                board[r][c + 1] == symbol &&
                board[r][c + 2] == symbol)
                return true;
        }
    }

    for (int c = 0; c < 4; c++) {
        for (int r = 0; r < 2; r++) {
            if (board[r][c] == symbol &&
                board[r + 1][c] == symbol &&
                board[r + 2][c] == symbol)
                return true;
        }
    }

    for (int r = 0; r < 2; r++) {
        for (int c = 0; c < 2; c++) {
            if (board[r][c] == symbol &&
                board[r + 1][c + 1] == symbol &&
                board[r + 2][c + 2] == symbol)
                return true;

            if (board[r][c + 2] == symbol &&
                board[r + 1][c + 1] == symbol &&
                board[r + 2][c] == symbol)
                return true;
        }
    }

    return false;
}

bool Game7Board::has_won(char symbol) const {
    return has_three(symbol);
}

bool Game7Board::update_board(const bgf::Move<char>& move) {
    if (!move.has_origin())
        return false;

    auto origin = move.get_origin();

    int fromR = origin->first;
    int fromC = origin->second;

    int toR = move.get_x();
    int toC = move.get_y();

    char symbol = move.get_symbol();

    if (!in_bounds(fromR, fromC) || !in_bounds(toR, toC))
        return false;

    if (board[fromR][fromC] != symbol)
        return false;

    if (board[toR][toC] != ' ')
        return false;

    int rowDistance = fromR - toR;
    int colDistance = fromC - toC;

    if (rowDistance < 0) rowDistance = -rowDistance;
    if (colDistance < 0) colDistance = -colDistance;

    if (rowDistance + colDistance != 1)
        return false;

    board[fromR][fromC] = ' ';
    board[toR][toC] = symbol;

    n_moves++;

    return true;
}

bool Game7Board::undo_move(const bgf::Move<char>& move) {
    auto origin = move.get_origin();

    if (!origin)
        return false;

    int fromR = origin->first;
    int fromC = origin->second;

    int toR = move.get_x();
    int toC = move.get_y();

    char symbol = move.get_symbol();

    if (!in_bounds(fromR, fromC) || !in_bounds(toR, toC))
        return false;

    if (board[toR][toC] != symbol || board[fromR][fromC] != ' ')
        return false;

    board[toR][toC] = ' ';
    board[fromR][fromC] = symbol;

    if (n_moves > 0)
        n_moves--;

    return true;
}

bool Game7Board::is_win(const bgf::Player<char>& player) const {
    return has_three(player.get_symbol());
}

bool Game7Board::is_draw(const bgf::Player<char>& player) const {
    char other = (player.get_symbol() == 'X') ? 'O' : 'X';

    return get_valid_moves(player.get_symbol()).empty() ||
           get_valid_moves(other).empty();
}

std::vector<bgf::Move<char>>
Game7Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    int rowChange[] = {-1, 1, 0, 0};
    int colChange[] = {0, 0, -1, 1};

    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            if (board[r][c] != symbol)
                continue;
            
            for (int i = 0; i < 4; i++) {

                int newR = r + rowChange[i];
                int newC = c + colChange[i];

                if (in_bounds(newR, newC) &&
                    board[newR][newC] == ' ') {

                    moves.emplace_back(
                        newR, newC, symbol, r, c
                    );
                }
            }
        }
    }

    return moves;
}

Game7SmartAI::Game7SmartAI(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

std::optional<bgf::Move<char>> Game7SmartAI::choose_move() {
    const Game7Board* currentBoard =
        dynamic_cast<const Game7Board*>(get_board_ptr());

    if (currentBoard == nullptr)
        return std::nullopt;

    char mySymbol = get_symbol();

    char opponentSymbol = (mySymbol == 'X') ? 'O' : 'X';

    auto moves = currentBoard->get_valid_moves(mySymbol);

    if (moves.empty())
        return std::nullopt;

    for (const auto& move : moves) {
        Game7Board testBoard = *currentBoard;

        testBoard.update_board(move);

        if (testBoard.has_won(mySymbol))
            return move;
    }

    for (const auto& move : moves) {

        Game7Board testBoard = *currentBoard;

        testBoard.update_board(move);

        auto opponentMoves =
            testBoard.get_valid_moves(opponentSymbol);

        bool opponentCanWin = false;

        for (const auto& opponentMove : opponentMoves) {

            Game7Board anotherBoard = testBoard;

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

Game7ConsoleUI::Game7ConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
Game7ConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    for (int i = 0; i < 2; i++) {
        std::string name =
            prompt_player_name("Player " + std::to_string(i + 1));

        bgf::PlayerType type =
            prompt_player_type("Player " + std::to_string(i + 1));

        char symbol = (i == 0) ? 'X' : 'O';

        if (type == bgf::PlayerType::HUMAN) {
            players[i] =
                std::make_shared<bgf::Player<char>>(
                    name, symbol, bgf::PlayerType::HUMAN
                );
        }

        else if (type == bgf::PlayerType::RANDOM) {
            players[i] =
                std::make_shared<bgf::RandomPlayer<char>>(
                    name, symbol
                );
        }

        else {
            players[i] =
                std::make_shared<Game7SmartAI>(
                    name, symbol
                );
        }
    }

    return players;
}

std::optional<bgf::Move<char>>
Game7ConsoleUI::get_human_move(const bgf::Player<char>& player) {

    int fromR, fromC, toR, toC;

    while (true) {
        std::cout << player.get_name()
                  << " (" << player.get_symbol() << ")\n";

        std::cout << "Enter FROM row and column: ";

        if (!(std::cin >> fromR >> fromC)) {
            if (std::cin.eof())
                return std::nullopt;

            std::cout << "Invalid input! Enter numbers only.\n";

            std::cin.clear();

            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );

            continue;
        }

        std::cout << "Enter TO row and column: ";

        if (!(std::cin >> toR >> toC)) {
            if (std::cin.eof())
                return std::nullopt;

            std::cout << "Invalid input! Enter numbers only.\n";

            std::cin.clear();

            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );

            continue;
        }

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );

        if (fromR < 0 || fromR >= 4 ||
            fromC < 0 || fromC >= 4 ||
            toR < 0 || toR >= 4 ||
            toC < 0 || toC >= 4) {

            std::cout << "Invalid position! Enter values from 0 to 3.\n";
            continue;
        }

        const bgf::Board<char>* board = player.get_board_ptr();

        if (board == nullptr)
            return std::nullopt;

        if (board->get_cell(fromR, fromC) != player.get_symbol()) {
            std::cout << "Invalid move! Choose your own piece.\n";
            continue;
        }

        if (board->get_cell(toR, toC) != ' ') {
            std::cout << "Invalid move! Destination is not empty.\n";
            continue;
        }

        return bgf::Move<char>(
            toR,
            toC,
            player.get_symbol(),
            fromR,
            fromC
        );
    }
}
