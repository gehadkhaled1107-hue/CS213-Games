#include "Four_in_a_row.h"
#include <cstdlib>
#include <algorithm>

//                       Board                           //

FIARBoard::FIARBoard()
    : bgf::Board<char>(6, 7, BLANK) {
}

bool FIARBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x(); //ignored
    int y = move.get_y();
    char sym = move.get_symbol();

    if (y<0 || y>6 || (sym != 'X' && sym != 'O' )) {
        return false;
    }

    for(int row=5 ; row>=0 ; row--){
        if(board[row][y] == BLANK){
            board[row][y] = sym;
            ++n_moves;
            return true;
        }
    }
    return false;
}


bool FIARBoard::is_win(const bgf::Player<char>& player) const {
    char sym = player.get_symbol();

    for (int row = 0; row < 6; row++) {
        for (int col = 0; col < 7; col++) {

            if (col <= 3 &&
                board[row][col] == sym &&
                board[row][col+1] == sym &&
                board[row][col+2] == sym &&
                board[row][col+3] == sym) {
                return true;
            }

            if (row <= 2 &&
                board[row][col] == sym &&
                board[row+1][col] == sym &&
                board[row+2][col] == sym &&
                board[row+3][col] == sym) {
                return true;
            }

            if (row <= 2 && col <= 3 &&
                board[row][col] == sym &&
                board[row+1][col+1] == sym &&
                board[row+2][col+2] == sym &&
                board[row+3][col+3] == sym) {
                return true;
            }

            if (row <= 2 && col >= 3 &&
                board[row][col] == sym &&
                board[row+1][col-1] == sym &&
                board[row+2][col-2] == sym &&
                board[row+3][col-3] == sym) {
                return true;
            }
        }
    }

    return false;
}

bool FIARBoard::is_draw(const bgf::Player<char>& player) const{
    return n_moves == 42;
}

std::vector<bgf::Move<char>> FIARBoard::get_valid_moves(char symbol) const{
    std::vector<bgf::Move<char>> valid_moves;

    for (int col = 0; col < 7; col++) {
        for (int row=5 ; row>=0 ; row--) {
            if(board[row][col] != BLANK){
                continue;
            }
            valid_moves.push_back(bgf::Move<char>(row, col, symbol));
            break;
        }
    }
    return valid_moves;
}

//                       Smart AI                           //

FIARSmartPlayer::FIARSmartPlayer(const std::string& name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI),
      me_player(name, symbol, bgf::PlayerType::AI),
      opp_player("opponent", (symbol == 'X') ? 'O' : 'X', bgf::PlayerType::AI) {
}

// Heuristic: how good is this board for me? (positive = good for me)
int FIARSmartPlayer::evaluate(const FIARBoard& board) const {
    char opp = (symbol == 'X') ? 'O' : 'X';
    int score = 0;

    // pieces in the center column are more valuable
    for (int row = 0; row < 6; row++) {
        if (board.get_cell(row, 3) == symbol) score += 3;
        else if (board.get_cell(row, 3) == opp) score -= 3;
    }

    // look at every window of 4 cells (horizontal, vertical, 2 diagonals)
    int dr[4] = {0, 1, 1, 1};
    int dc[4] = {1, 0, 1, -1};

    for (int row = 0; row < 6; row++) {
        for (int col = 0; col < 7; col++) {
            for (int d = 0; d < 4; d++) {
                int end_row = row + 3 * dr[d];
                int end_col = col + 3 * dc[d];
                if (end_row < 0 || end_row > 5 || end_col < 0 || end_col > 6) {
                    continue;
                }

                int mine = 0, theirs = 0, empty = 0;
                for (int k = 0; k < 4; k++) {
                    char cell = board.get_cell(row + k * dr[d], col + k * dc[d]);
                    if (cell == symbol) mine++;
                    else if (cell == opp) theirs++;
                    else empty++;
                }

                if (mine == 3 && empty == 1) score += 5;
                else if (mine == 2 && empty == 2) score += 2;

                if (theirs == 3 && empty == 1) score -= 4;
                else if (theirs == 2 && empty == 2) score -= 1;
            }
        }
    }
    return score;
}

int FIARSmartPlayer::minimax(const FIARBoard& board, int depth, int alpha, int beta) const {
    // X always plays first: even number of moves -> X turn
    char turn = (board.get_n_moves() % 2 == 0) ? 'X' : 'O';
    char last = (turn == 'X') ? 'O' : 'X';          // the player who just moved

    // 1) did the last move end the game?
    if (board.get_n_moves() > 0) {
        if (last == symbol && board.is_win(me_player)) return WIN_SCORE + depth;
        if (last != symbol && board.is_win(opp_player)) return -(WIN_SCORE + depth);
    }
    if (board.get_n_moves() == 42) return 0;        // full board = draw

    // 2) reached the thinking limit: estimate
    if (depth == 0) return evaluate(board);

    // 3) try every move, center columns first (makes pruning faster)
    std::vector<bgf::Move<char>> moves = board.get_valid_moves(turn);
    std::stable_sort(moves.begin(), moves.end(),
        [](const bgf::Move<char>& a, const bgf::Move<char>& b) {
            return std::abs(a.get_y() - 3) < std::abs(b.get_y() - 3);
        });

    if (turn == symbol) {                           // my turn: maximize
        int best = -INF;
        for (const auto& move : moves) {
            FIARBoard next = board;
            next.update_board(move);
            best = std::max(best, minimax(next, depth - 1, alpha, beta));
            alpha = std::max(alpha, best);
            if (alpha >= beta) break;               // opponent will never allow this branch
        }
        return best;
    } else {                                        // opponent turn: minimize
        int best = INF;
        for (const auto& move : moves) {
            FIARBoard next = board;
            next.update_board(move);
            best = std::min(best, minimax(next, depth - 1, alpha, beta));
            beta = std::min(beta, best);
            if (alpha >= beta) break;
        }
        return best;
    }
}

std::optional<bgf::Move<char>> FIARSmartPlayer::choose_move() {
    const FIARBoard* board = dynamic_cast<const FIARBoard*>(get_board_ptr());
    if (!board) {
        return std::nullopt;
    }

    std::vector<bgf::Move<char>> moves = board->get_valid_moves(symbol);
    std::stable_sort(moves.begin(), moves.end(),
        [](const bgf::Move<char>& a, const bgf::Move<char>& b) {
            return std::abs(a.get_y() - 3) < std::abs(b.get_y() - 3);
        });

    int best_value = -INF;
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : moves) {
        FIARBoard next = *board;
        next.update_board(move);

        int value = minimax(next, DEPTH - 1, -INF, INF);

        if (value > best_value) {
            best_value = value;
            best_move = move;
        }
    }
    return best_move;
}


//                       ConsoleUI                           //

FIARConsoleUI::FIARConsoleUI()
    : bgf::ConsoleUI<char>(6) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FIARConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<FIARSmartPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> FIARConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int column;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter column (0 to 6): ";

    while (!(std::cin >> column ) || column < 0 || column > 6) {
        if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input type. Please enter an integer number\n";
        }
        else if (column < 0 || column > 6){
            std::cout << "Invalid input. Please enter number (column) between 0 and 6: ";
        }
    }
    return bgf::Move<char>('\0', column , player.get_symbol());
}