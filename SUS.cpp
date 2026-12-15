#include "SUS.h"

//                     Board                     //

SUSBoard::SUSBoard():
    bgf::Board<char>(3, 3, BLANK) , counted_lines(8, false){}

bool SUSBoard::update_board(const bgf::Move<char>& move){
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK || (sym != 'S' && sym != 'U' )) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;

    auto check_lines = [](int x , int y){
        std::vector<Line>lines;
        lines.push_back(static_cast<Line>(x));
        lines.push_back(static_cast<Line>(y+3));
        if(x == y){
            lines.push_back(Line::MAIN_DIAGONAL);
        }
        if(x+y == 2){
            lines.push_back(Line::SECONDARY_DIAGONAL);
        }
        return lines;
    };

    std::vector<Line> lines = check_lines(x,y);

    auto get_cells = [&](Line line , int x , int y){
    std::array<char, 3> valid_line;

    switch (line) {
        case Line::ROW_0:
        case Line::ROW_1:
        case Line::ROW_2:
            valid_line = {board[x][0] , board[x][1] , board[x][2]};
            break;
    
        case Line::COL_0:
        case Line::COL_1:
        case Line::COL_2:
            valid_line = {board[0][y] , board[1][y] , board[2][y]};
            break;
    
        case Line::MAIN_DIAGONAL:
            valid_line = {board[0][0] , board[1][1] , board[2][2]};
            break;
    
        case Line::SECONDARY_DIAGONAL:
            valid_line = {board[0][2] , board[1][1] , board[2][0]};
            break;
    }
    return valid_line;
    };

    for(Line line : lines ){
        int idx = static_cast<int>(line);

        if(counted_lines[idx]){
            continue;
        }

        std::array<char, 3> cells = get_cells(line, x, y);

        if (cells[0] == 'S' && cells[1] == 'U' && cells[2] == 'S') {

            (sym == 'S') ? score_s++ : score_u++ ;
            counted_lines[idx] = true;
        }
    }

    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    if(n_moves != 9){
        return false;
    }
    int score_1 = get_score('S');
    int score_2 = get_score('U');

    if(score_1 > score_2 && player.get_symbol() == 'S' ){
        return true;
    } else if (score_2 > score_1 && player.get_symbol() == 'U'){
        return true;
    }
    return false;
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const{
    if(n_moves != 9){
        return false;
    }
    int score_1 = get_score('S');
    int score_2 = get_score('U');

    if(score_1 == score_2){
        return true;
    }
    return false;
}

int SUSBoard::get_score(const char& symbol) const {
    return (symbol == 'S') ? score_s : score_u ;
}


std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const{
    std::vector<bgf::Move<char>> valid_moves;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] != BLANK) {
                continue;
            }

            valid_moves.push_back(bgf::Move<char>(i, j, symbol));
        }
    }

    return valid_moves;
}

std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
    return std::make_unique<SUSBoard>(*this);
}


//                     Smart AI                     //

SUSSmartPlayer::SUSSmartPlayer(const std::string& name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

int SUSSmartPlayer::minimax(const SUSBoard& board) const {
    char other = (symbol == 'S') ? 'U' : 'S';

    if (board.get_n_moves() == 9) {
        return board.get_score(symbol) - board.get_score(other);
    }

    char turn = (board.get_n_moves() % 2 == 0) ? 'S' : 'U';
    bool my_turn = (turn == symbol);

    int best = my_turn ? -100 : 100;

    for (const auto& move : board.get_valid_moves(turn)) {
        SUSBoard next = board;
        next.update_board(move);

        int value = minimax(next);

        if (my_turn) {
            best = std::max(best, value);
        } else {
            best = std::min(best, value);
        }
    }
    return best;
}

std::optional<bgf::Move<char>> SUSSmartPlayer::choose_move() {
    const SUSBoard* board = dynamic_cast<const SUSBoard*>(get_board_ptr());
    if (!board) {
        return std::nullopt;
    }

    int best_value = -100;
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : board->get_valid_moves(symbol)) {
        SUSBoard next = *board;
        next.update_board(move);

        int value = minimax(next);

        if (value > best_value) {
            best_value = value;
            best_move = move;
        }
    }
    return best_move;
}


//                       ConsoleUI                           //

SUSConsoleUI::SUSConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<SUSSmartPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
            };

            return {
                create_player("Player S", 'S'),
                create_player("Player U", 'U')
            };
        }


std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int row, column;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter row and column (0 to 2): ";

    while (!(std::cin >> row >> column ) || row < 0 || row > 2 || column < 0 || column > 2) {
        if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input type. Please enter an integer number\n";
        }
        else if (row < 0 || row > 2 || column < 0 || column > 2) {
            std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
        }
    }
    return bgf::Move<char>(row, column , player.get_symbol());
}

