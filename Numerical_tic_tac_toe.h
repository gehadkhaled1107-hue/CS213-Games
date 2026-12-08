#pragma once
#include "BoardGame_Framework.h"

class numerical_board : public bgf::Board<int> {
private:
	static constexpr int BLANK = 0;
public:
	numerical_board();
	bool update_board(const bgf::Move<int>& move) override;
	bool is_win(const bgf::Player<int>& player) const override;
	bool is_draw(const bgf::Player<int>& player) const override;

	std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;
};