#include "BoardGame_Framework.h"
#include <iostream>
#include "XO_5x5_Tic_Tac_Toe.h"
void play_5x5_xo() {
    auto ui = std::make_shared<XO_5x5_ConsoleUI>();
    auto board = std::make_shared<XO_5x5_board>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
