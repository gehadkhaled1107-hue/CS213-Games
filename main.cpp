#include "BoardGame_Framework.h"
#include <iostream>
#include "Infinity_Tic_Tac_Toe.h"

void play_Infinity_Tic_Tac_Toe() {
    auto ui = std::make_shared<Infinity_ConsoleUI>();
    auto board = std::make_shared<Infinity_board>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
