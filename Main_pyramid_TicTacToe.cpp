#include "pyramid_TicTacToe.h"
#include <memory>

int main() {
    auto board = std::make_shared<PyramidBoard>();

    auto ui = std::make_shared<PyramidConsoleUI>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);

    game.run();

    return 0;
}