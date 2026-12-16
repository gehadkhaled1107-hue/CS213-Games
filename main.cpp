#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include <iostream>
#include "Word_Tic_Tac_Toe.h"
#include "XO_5x5_Tic_Tac_Toe.h"
#include "Infinity_Tic_Tac_Toe.h"

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_5x5_xo() {
    auto ui = std::make_shared<XO_5x5_ConsoleUI>();
    auto board = std::make_shared<XO_5x5_board>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_Word_Tic_Tac_Toe() {
    auto ui = std::make_shared<Word_ConsoleUI>();
    auto board = std::make_shared<Word_board>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_Infinity_Tic_Tac_Toe() {
    auto ui = std::make_shared<Infinity_ConsoleUI>();
    auto board = std::make_shared<Infinity_board>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. Classic X-O (3x3)\n"
            << "2. XO (5 X 5 )\n"
            << "3. Word_Tic_Tac_Toe\n"
            << "4. Infinity_Tic_Tac_Toe\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1:
            play_xo();
            break;
        case 2:
            play_5x5_xo();
            break;
        case 3:
            play_Word_Tic_Tac_Toe();
            break;
        case 4:
            play_Infinity_Tic_Tac_Toe();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}
