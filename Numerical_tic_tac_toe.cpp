#include "Numerical_tic_tac_toe.h"

numerical_board::numerical_board() : bgf::Board<int>(3, 3, BLANK) {

}
bool numerical_board::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int sym = move.get_symbol();
    if (!in_bounds(x, y) || board[x][y] != BLANK ) {
        return false;
    }
    if (sym < 1 || sym>9) {
        return false;
    }
    if ((n_moves % 2 == 0 && sym % 2 == 0) || (n_moves % 2 != 0 && sym % 2 != 0)) {
        return false;
    }
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == sym) {
                return false;
            }
        }
    }
    board[x][y] = sym;
    ++n_moves;
    return true;
}
bool numerical_board::is_win(const bgf::Player<int>& player) const {
    if ((board[0][0] + board[1][1] + board[2][2] == 15 && board[0][0] != BLANK && board[1][1] != BLANK &&
        board[2][2] != BLANK ) ||
        (board[0][2] + board[1][1] + board[2][0] == 15 && board[0][2] != BLANK && board[1][1] != BLANK &&
            board[2][0] != BLANK)) {
        return true;
    }
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] + board[i][1] + board[i][2] == 15 && board[i][0] != BLANK &&
            board[i][1] != BLANK && board[i][2] != BLANK ) {
            return true;
        }
        if (board[0][i] + board[1][i] + board[2][i] == 15 && board[0][i] != BLANK
            && board[1][i] != BLANK && board[2][i] != BLANK) {
            return true;
        }
    }
    return false;
}
bool numerical_board::is_draw(const bgf::Player<int>& player) const {
    if (n_moves == 9 && !is_win(player)) {
        return true;
    }
    return false;
}

std::vector<bgf::Move<int>> numerical_board::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] == BLANK) {
                for (int num = 1; num <= 9; ++num) {
                    bool exist = false;
                    for (int r = 0; r < 3; ++r) {
                        for (int c = 0; c < 3; ++c) {
                            if (board[r][c] == num) {
                                exist = true;
                                break;
                            }
                        }
                        if (exist) {
                            break;
                        }
                    }
                    if (!exist && ((n_moves % 2 == 0 && num % 2 != 0) || (n_moves % 2 != 0 && num % 2 == 0))) {
                        moves.emplace_back(i, j, num);
                    }
                }
            }
        }
    }
    return moves;
}