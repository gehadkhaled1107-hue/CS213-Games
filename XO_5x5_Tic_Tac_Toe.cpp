#include "XO_5x5_Tic_Tac_Toe.h"
XO_5x5_board::XO_5x5_board() : bgf::Board<char>(5, 5, BLANK) {

}
bool XO_5x5_board::update_board(const bgf::Move<char>& move) {
	int x = move.get_x();
	int y = move.get_y();
	char sym = move.get_symbol();
	if (!in_bounds(x, y) || board[x][y] != BLANK) {
		return false;
	}
	board[x][y] = sym;
	++n_moves;
	return true;
}
bool XO_5x5_board::undo_move(const bgf::Move<char>& move) {
	int x = move.get_x();
	int y = move.get_y();

	if (!in_bounds(x, y) || board[x][y] == BLANK) {
		return false;
	}
	board[x][y] = BLANK;
	--n_moves;
	return true;
}
std::pair<int, int> XO_5x5_board::counter(char s) const {
	int count_player = 0, count_other_player = 0;
	for (int i = 0; i < 5; ++i) {
		for (int j = 0; j < 5; ++j) {
			if (board[i][j]!=BLANK && i < 3 && board[i][j] == board[i + 1][j] && board[i][j] == board[i + 2][j]) {
				if (board[i][j] == s) { ++count_player; }
				else { ++count_other_player; }
			}
			if (board[i][j] != BLANK && j < 3 && board[i][j] == board[i][j + 1] && board[i][j] == board[i][j + 2]) {
				if (board[i][j] == s) { ++count_player; }
				else { ++count_other_player; }
			}
			if (board[i][j] != BLANK && i < 3 && j < 3 && board[i][j] == board[i + 1][j + 1] && board[i][j] == board[i + 2][j + 2]) {
				if (board[i][j] == s) { ++count_player; }
				else { ++count_other_player; }
			}
			if (board[i][j] != BLANK && j > 1 && i < 3 && board[i][j] == board[i + 1][j - 1] && board[i][j] == board[i + 2][j - 2]) {
				if (board[i][j] == s) { ++count_player; }
				else { ++count_other_player; }
			}
		}
	}
	return { count_player,count_other_player };
}
int XO_5x5_board::calculate_grade(char symbol) const {
	std::pair<int, int> counters = counter(symbol);
	return counters.first - counters.second;
}
bool XO_5x5_board::is_win(const bgf::Player<char>& player) const {
	char s = player.get_symbol();
	if (n_moves == 24) {
		std::pair<int, int> counters = XO_5x5_board::counter(s);
		if (counters.first > counters.second) {
			return true;
		}
		else {
			return false;
		}
	}
	return false;
}
bool XO_5x5_board::is_draw(const bgf::Player<char>& player) const {
	char s = player.get_symbol();
	if (n_moves == 24) {
		std::pair<int, int> counters = XO_5x5_board::counter(s);
		if (counters.first == counters.second) {
			return true;
		}
		else {
			return false;
		}
	}
	return false;
}
bool XO_5x5_board::is_lose(const bgf::Player<char>& player) const {
	char s = player.get_symbol();
	if (n_moves == 24) {
		std::pair<int, int> counters = XO_5x5_board::counter(s);
		if (counters.first < counters.second) {
			return true;
		}
		else {
			return false;
		}
	}
	return false;
}
std::unique_ptr<bgf::Board<char>> XO_5x5_board::clone() const {
	return std::make_unique<XO_5x5_board>(*this);
}
std::vector<bgf::Move<char>> XO_5x5_board::get_valid_moves(char symbol) const {
	std::vector<bgf::Move<char>> moves;
	if (n_moves == 24) {
		return moves;
	}
	for (int i = 0; i < 5; ++i) {
		for (int j = 0; j < 5; ++j) {
			if (board[i][j] == BLANK) {
				moves.emplace_back(i, j, symbol);
			}
		}
	}
	return moves;
}
XO_5x5_MinimaxPlayer::XO_5x5_MinimaxPlayer(std::string name, char symbol)
	: bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}
char XO_5x5_MinimaxPlayer::opponent_symbol() const {
	return (this->symbol == 'X') ? 'O' : 'X';
}
int XO_5x5_MinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
	bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
	bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);
	if (sim_board.is_win(self_probe)) return 100 - depth;
	if (sim_board.is_win(opp_probe)) return depth - 100;
	if (sim_board.is_draw(self_probe)) return 0;
	if (depth == 3) {
		const auto& board_5x5 = static_cast<const XO_5x5_board&>(sim_board);
		return board_5x5.calculate_grade(this->symbol);
	}
	if (is_maximizing) {
		int best_score = std::numeric_limits<int>::min();
		for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
			sim_board.update_board(move);
			best_score = std::max(best_score, minimax(sim_board, depth + 1, false));
			sim_board.undo_move(move);
		}
		return best_score;
	}
	else {
		int best_score = std::numeric_limits<int>::max();
		for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
			sim_board.update_board(move);
			best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
			sim_board.undo_move(move);
		}
		return best_score;
	}
}
std::optional<bgf::Move<char>> XO_5x5_MinimaxPlayer::choose_move() {
	const bgf::Board<char>* board = this->get_board_ptr();
	if (!board) return std::nullopt;

	std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
	if (!sim_board) return std::nullopt;

	std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
	if (candidates.empty()) return std::nullopt;

	int best_score = std::numeric_limits<int>::min();
	std::optional<bgf::Move<char>> best_move = std::nullopt;

	for (const auto& move : candidates) {
		sim_board->update_board(move);
		int score = minimax(*sim_board, 0, false);
		sim_board->undo_move(move);

		if (score > best_score) {
			best_score = score;
			best_move = move;
		}
	}

	return best_move;
}
XO_5x5_ConsoleUI::XO_5x5_ConsoleUI(): bgf::ConsoleUI<char>(3) {

}
std::array<std::shared_ptr<bgf::Player<char>>, 2> XO_5x5_ConsoleUI::setup_players() {
	auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<XO_5x5_MinimaxPlayer>(name, symbol);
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
std::optional<bgf::Move<char>> XO_5x5_ConsoleUI::get_human_move(const bgf::Player<char>& player) {
	int x, y;
	std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
		<< "), enter x and y (0 to 4): ";

	while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
	}

	return bgf::Move<char>(x, y, player.get_symbol());
}

