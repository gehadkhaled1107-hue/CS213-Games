#include "Four_in_a_row.h"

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


//                       ConsoleUI                           //

FIARConsoleUI::FIARConsoleUI()
    : bgf::ConsoleUI<char>(6) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FIARConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        while (type == bgf::PlayerType::AI) {
            display_message("COMING SOON, please Choose another type");
            type = prompt_player_type(label);
        }

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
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