#include "Infinity_Tic_Tac_Toe.h"

Infinity_board::Infinity_board() : bgf::Board<char>(3, 3, BLANK) {

}
bool Infinity_board::winning_rules(char s) const {
	for (int i = 0; i < 3; ++i) {
		if ((board[i][0] == s && board[i][1] == s && board[i][2] == s)
			|| (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
			return true;
		}
	}
	if ((board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
		(board[2][0] == s && board[0][2] == s && board[1][1] == s)) {
		return true;
	}
	return false;
}
bool Infinity_board::update_board(const bgf::Move<char>& move) {
	int x = move.get_x();
	int y = move.get_y();
	char sym = move.get_symbol();
	if (!in_bounds(x, y) || board[x][y] != BLANK) {
		return false;
	}
	board[x][y] = sym;
	move_order.push({ x,y });
	++n_moves;
	if (n_moves >= 7 && !winning_rules(sym)) {
		int remove_x = move_order.front().first;
		int remove_y = move_order.front().second;
		move_order.pop();
		board[remove_x][remove_y] = BLANK;
		--n_moves;
	}
	return true;
}
bool Infinity_board::is_win(const bgf::Player<char>& player) const {
	char s = player.get_symbol();
	return winning_rules(s);
}
bool Infinity_board::is_draw(const bgf::Player<char>& player) const {
	return false;
}
std::vector<bgf::Move<char>> Infinity_board::get_valid_moves(char symbol) const {
	std::vector<bgf::Move<char>> moves;
	for (int i = 0; i < 3; ++i) {
		for (int j = 0; j < 3; ++j) {
			if (board[i][j] == BLANK) {
				moves.emplace_back(i, j,symbol);
			}
		}
	}
	return moves;
}

Infinity_ConsoleUI::Infinity_ConsoleUI() : bgf::ConsoleUI<char>(3){

}
std::array<std::shared_ptr<bgf::Player<char>>, 2> Infinity_ConsoleUI::setup_players() {
	auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
		std::string name = prompt_player_name(label);
		bgf::PlayerType type = prompt_player_type(label);

		while (type == bgf::PlayerType::AI) {
			std::cout << "Smart AI is unavailable. Choose Human or Random.\n";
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
std::optional<bgf::Move<char>> Infinity_ConsoleUI::get_human_move(const bgf::Player<char>& player) {
	int x, y;
	std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
		<< "), enter x and y (0 to 2): ";

	while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
	}

	return bgf::Move<char>(x, y, player.get_symbol());
}