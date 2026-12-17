#include"Word_Tic_Tac_Toe.h"
#include <fstream>
Word_board::Word_board() : bgf::Board<char>(3, 3, BLANK) {
	std::ifstream file("dic.txt");
	if (!file) {
		throw std::runtime_error("could not open dic.txt");
	}
	std::string word;
	while (file >> word) {
		dictionary.insert(word);
	}
} 
bool Word_board::update_board(const bgf::Move<char>& move) {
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
bool Word_board::undo_move(const bgf::Move<char>& move) {
	int x = move.get_x();
	int y = move.get_y();
	if (!in_bounds(x, y) || board[x][y] == BLANK) {
		return false;
	}
	board[x][y] = BLANK;
	--n_moves;
	return true;
}

bool Word_board::is_win(const bgf::Player<char>& player) const {
	std::string word_dia, word_inverse_dia;
	for (int i = 0; i < 3; ++i) {
		std::string word;
		word += board[i][0];
		word += board[i][1];
		word += board[i][2];
		if (dictionary.count(word) > 0) {
			return true;
		}
		word.clear();
		word += board[0][i];
		word += board[1][i];
		word += board[2][i];
		if (dictionary.count(word) > 0) {
			return true;
		}
	}
	word_dia += board[0][0];
	word_dia += board[1][1];
	word_dia += board[2][2];
	if (dictionary.count(word_dia) > 0) {
		return true;
	}
	word_inverse_dia += board[0][2];
	word_inverse_dia += board[1][1];
	word_inverse_dia += board[2][0];
	if (dictionary.count(word_inverse_dia) > 0) {
		return true;
	}
	return false;
}
bool Word_board::is_draw(const bgf::Player<char>& player) const {
	if (n_moves == 9 && !is_win(player)) {
		return true;
	}
	return false;
}
std::unique_ptr<bgf::Board<char>> Word_board::clone() const {
	return std::make_unique<Word_board>(*this);
}
std::vector<bgf::Move<char>> Word_board::get_valid_moves(char symbol) const {
	std::vector<bgf::Move<char>> moves;
	for (int i = 0; i < 3; ++i) {
		for (int j = 0; j < 3; ++j) {
			if (board[i][j] == BLANK) {
				for (char letter = 'A'; letter <= 'Z'; ++letter) {
					moves.emplace_back(i, j, letter);
				}
			}
		}
	}
	return moves;
}
Word_MinimaxPlayer::Word_MinimaxPlayer(std::string name, char symbol) : 
	bgf::Player<char> (std::move(name), symbol, bgf::PlayerType::AI){

}
char Word_MinimaxPlayer::opponent_symbol() const {
	return (this->symbol == '1' ? '2' : '1');
}
int Word_MinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
	bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
	bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);
	if (sim_board.is_draw(self_probe)) return 0;
	if (depth == 1) return 0;
	if (is_maximizing) {
		int best_score = std::numeric_limits<int>::min();
		for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
			sim_board.update_board(move);
			int score = sim_board.is_win(self_probe)? 10 : minimax(sim_board, depth + 1, false);
			best_score = std::max(best_score, score);
			sim_board.undo_move(move);
		}
		return best_score;
	}
	else {
		int best_score = std::numeric_limits<int>::max();
		for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
			sim_board.update_board(move);
			int score = sim_board.is_win(opp_probe)? -10 : minimax(sim_board, depth + 1, true);
			best_score = std::min(best_score, score);
			sim_board.undo_move(move);
		}
		return best_score;
	}
}
std::optional<bgf::Move<char>> Word_MinimaxPlayer::choose_move() {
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
		int score = sim_board->is_win(*this)? 10: minimax(*sim_board, 0, false);
		sim_board->undo_move(move);
		if (score > best_score) {
			best_score = score;
			best_move = move;
		}
	}
	return best_move;
}
Word_ConsoleUI::Word_ConsoleUI() : bgf::ConsoleUI<char>(3) {

}

std::array<std::shared_ptr<bgf::Player<char>>, 2> Word_ConsoleUI::setup_players() {
	auto create_players = [this](const std::string& label, char player_num)->std::shared_ptr<bgf::Player<char>> {
		std::string name = prompt_player_name(label);
		bgf::PlayerType type = prompt_player_type(label);
		switch (type) {
		case bgf::PlayerType::RANDOM:
			return std::make_shared<bgf::RandomPlayer<char>>(name, player_num);
		case bgf::PlayerType::AI:
			return std::make_shared<Word_MinimaxPlayer>(name, player_num);
		case bgf::PlayerType::HUMAN:
		default:
			return std::make_shared<bgf::Player<char>>(name, player_num, bgf::PlayerType::HUMAN);
		}
	};
	return {
		create_players("Player 1", '1'),
		create_players("Player 2", '2')
	};
}
std::optional<bgf::Move<char>> Word_ConsoleUI::get_human_move(const bgf::Player<char>& player) {
	int x, y;
	std::string sym;
	std::cout << "\n" << player.get_name() << " , enter x and y (0 to 2) and a letter from A to Z: ";
	while (!(std::cin >> x >> y >> sym) || x > 2 || y > 2 || x < 0 || y < 0 || sym.size() != 1 || sym[0] < 'A' || sym[0] > 'Z') {
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		std::cout << "Invalid input. Please enter two numbers between 0 and 2 and a letter from A to Z: ";
	}
	return bgf::Move<char>(x, y, sym[0]);
}
