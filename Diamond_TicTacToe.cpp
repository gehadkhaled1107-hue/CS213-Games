
#include "Diamond_TicTacToe.h"
#include <iostream>
#include <cstdlib>
#include <limits>
#include <algorithm>
#include <climits>

// ==================== Board ====================

DiamondBoard::DiamondBoard()
    : bgf::Board<char>(5, 5, BLANK)
{
    board[0][0] = BLOCKED;
    board[0][1] = BLOCKED;
    board[0][3] = BLOCKED;
    board[0][4] = BLOCKED;

    board[1][0] = BLOCKED;
    board[1][4] = BLOCKED;

    board[3][0] = BLOCKED;
    board[3][4] = BLOCKED;

    board[4][0] = BLOCKED;
    board[4][1] = BLOCKED;
    board[4][3] = BLOCKED;
    board[4][4] = BLOCKED;
}

// Update Board
bool DiamondBoard::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK)
        return false;

    if (symbol != 'X' && symbol != 'O')
        return false;

    board[x][y] = symbol;
    n_moves++;

    return true;
}

// Undo Move
bool DiamondBoard::undo_move(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != move.get_symbol())
        return false;

    board[x][y] = BLANK;
    n_moves--;

    return true;
}

// Check Win
bool DiamondBoard::is_win(const bgf::Player<char>& player) const
{
    char symbol = player.get_symbol();

    int dx[] = {0, 1, 1, 1};
    int dy[] = {1, 0, 1, -1};

    bool line3[4] = {};
    bool line4[4] = {};

    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (board[i][j] != symbol)
                continue;

            for (int d = 0; d < 4; d++)
            {
                int count = 1;
                int x = i + dx[d];
                int y = j + dy[d];

                while (in_bounds(x, y) && board[x][y] == symbol)
                {
                    count++;
                    x += dx[d];
                    y += dy[d];
                }

                if (count >= 3)
                    line3[d] = true;

                if (count >= 4)
                    line4[d] = true;
            }
        }
    }

    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            if (i != j && line3[i] && line4[j])
                return true;
        }
    }

    return false;
}

// Check Draw
bool DiamondBoard::is_draw(const bgf::Player<char>& player) const
{
    return n_moves == PLAYABLE_CELLS && !is_win(player);
}

// Clone Board
std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const
{
    return std::make_unique<DiamondBoard>(*this);
}

// Get Valid Moves
std::vector<bgf::Move<char>>
DiamondBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (board[i][j] == BLANK)
                moves.emplace_back(i, j, symbol);
        }
    }

    return moves;
}

// ==================== AI ====================

// AI Constructor
DiamondAIPlayer::DiamondAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI)
{
}

// Evaluate Board
int DiamondAIPlayer::evaluate(const DiamondBoard& board) const
{
    const char ai = this->get_symbol();
    const char opponent = (ai == 'X') ? 'O' : 'X';

    const int weights3[] = {0, 2, 10, 50};
    const int weights4[] = {0, 1, 5, 20, 100};

    const int dx[] = {0, 1, 1, 1};
    const int dy[] = {1, 0, 1, -1};

    int score = 0;

    for (int length = 3; length <= 4; length++)
    {
        for (int i = 0; i < 5; i++)
        {
            for (int j = 0; j < 5; j++)
            {
                for (int d = 0; d < 4; d++)
                {
                    int aiCount = 0;
                    int opponentCount = 0;
                    bool valid = true;

                    for (int k = 0; k < length; k++)
                    {
                        int x = i + k * dx[d];
                        int y = j + k * dy[d];

                        if (!board.in_bounds(x, y))
                        {
                            valid = false;
                            break;
                        }

                        char cell = board.get_cell(x, y);

                        if (cell == '#')
                        {
                            valid = false;
                            break;
                        }

                        if (cell == ai)
                            aiCount++;
                        else if (cell == opponent)
                            opponentCount++;
                    }

                    if (!valid || (aiCount > 0 && opponentCount > 0))
                        continue;

                    if (length == 3)
                    {
                        score += weights3[aiCount];
                        score -= weights3[opponentCount];
                    }
                    else
                    {
                        score += weights4[aiCount];
                        score -= weights4[opponentCount];
                    }
                }
            }
        }
    }

    return score;
}

// Minimax with Alpha-Beta Pruning
int DiamondAIPlayer::minimax(
    DiamondBoard& board,
    char currentSymbol,
    int depth,
    int alpha,
    int beta
) const
{
    char aiSymbol = this->get_symbol();
    char opponent = (aiSymbol == 'X') ? 'O' : 'X';

    bgf::Player<char> ai("AI", aiSymbol, bgf::PlayerType::AI);
    bgf::Player<char> enemy("Enemy", opponent, bgf::PlayerType::HUMAN);

    if (board.is_win(ai))
        return 10000 - depth;

    if (board.is_win(enemy))
        return -10000 + depth;

    if (board.get_n_moves() == 13)
        return 0;

    if (depth >= MAX_DEPTH)
        return evaluate(board);

    auto moves = board.get_valid_moves(currentSymbol);

    if (moves.empty())
        return 0;

    bool maximizing = (currentSymbol == aiSymbol);
    int best = maximizing ? INT_MIN : INT_MAX;

    char nextSymbol = maximizing ? opponent : aiSymbol;

    for (const auto& move : moves)
    {
        if (!board.update_board(move))
            continue;

        int score = minimax(
            board,
            nextSymbol,
            depth + 1,
            alpha,
            beta
        );

        board.undo_move(move);

        if (maximizing)
        {
            best = std::max(best, score);
            alpha = std::max(alpha, best);
        }
        else
        {
            best = std::min(best, score);
            beta = std::min(beta, best);
        }

        if (beta <= alpha)
            break;
    }

    return best;
}

// Choose AI Move
std::optional<bgf::Move<char>>
DiamondAIPlayer::choose_move()
{
    auto original = this->get_board_ptr();

    if (!original)
        return std::nullopt;

    auto copy = original->clone();
    auto board = dynamic_cast<DiamondBoard*>(copy.get());

    if (!board)
        return std::nullopt;

    auto moves = board->get_valid_moves(this->get_symbol());

    int bestScore = INT_MIN;
    std::optional<bgf::Move<char>> bestMove;

    int alpha = INT_MIN;
    int beta = INT_MAX;

    char opponent = (this->get_symbol() == 'X') ? 'O' : 'X';

    for (const auto& move : moves)
    {
        if (!board->update_board(move))
            continue;

        int score = minimax(
            *board,
            opponent,
            1,
            alpha,
            beta
        );

        board->undo_move(move);

        if (score > bestScore)
        {
            bestScore = score;
            bestMove = move;
        }

        alpha = std::max(alpha, bestScore);
    }

    return bestMove;
}

// ==================== Console UI ====================

DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(3)
{
}

// Setup Players
std::array<std::shared_ptr<bgf::Player<char>>, 2>
DiamondConsoleUI::setup_players()
{
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    std::string name;
    int choice;

    for (int i = 0; i < 2; i++)
    {
        char symbol = (i == 0) ? 'X' : 'O';

        std::cout << "Enter Player " << i + 1 << " name: ";
        std::getline(std::cin >> std::ws, name);

        std::cout << "Choose player type:\n"
                  << "1. Human\n"
                  << "2. Random\n"
                  << "3. Smart AI\n"
                  << "Choice: ";

        while (!(std::cin >> choice) || choice < 1 || choice > 3)
        {
            if (std::cin.eof())
                std::exit(0);

            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );

            std::cout << "Enter 1, 2 or 3: ";
        }

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );

        if (choice == 1)
        {
            players[i] = std::make_shared<bgf::Player<char>>(
                name, symbol, bgf::PlayerType::HUMAN
            );
        }
        else if (choice == 2)
        {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(
                name, symbol
            );
        }
        else
        {
            players[i] = std::make_shared<DiamondAIPlayer>(
                name, symbol
            );
        }
    }

    return players;
}

// Get Human Move
std::optional<bgf::Move<char>>
DiamondConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int x, y;

    while (true)
    {
        std::cout << player.get_name() << " ("
                  << player.get_symbol()
                  << "), enter row and column (0-4): ";

        if (!(std::cin >> x >> y))
        {
            if (std::cin.eof())
                std::exit(0);

            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );

            std::cout << "Invalid input. Try again.\n";
            continue;
        }

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );

        if (x < 0 || x > 4 || y < 0 || y > 4)
        {
            std::cout << "Coordinates must be between 0 and 4.\n";
            continue;
        }

        return bgf::Move<char>(x, y, player.get_symbol());
    }
}
