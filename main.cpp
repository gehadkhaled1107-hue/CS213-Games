#include "BoardGame_Framework.h"
#include <iostream>
#include "Word_Tic_Tac_Toe.h"

void play_Word_Tic_Tac_Toe() {
    auto ui = std::make_shared<Word_ConsoleUI>();
    auto board = std::make_shared<Word_board>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

