#include "4-4_TicTacToe.h"

int main() {
    auto board = std::make_shared<Game7Board>();

    auto ui = std::make_shared<Game7ConsoleUI>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);

    game.run();

    return 0;
}