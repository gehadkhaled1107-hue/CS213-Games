#include "BoardGame_Framework.h"

#include "XO_Game.h"
#include "SUS.h"
#include "Four_in_a_row.h"
#include "XO_5x5_Tic_Tac_Toe.h"
#include "Word_Tic_Tac_Toe.h"
#include "Misere_Game.h"
#include "Diamond_TicTacToe.h"
#include "4-4_TicTacToe.h"
#include "pyramid_TicTacToe.h"
#include "Numerical.h"
#include "Infinity_Tic_Tac_Toe.h"
#include "Memory.h"

#include <iostream>
#include <memory>
#include <limits>

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_sus() {
    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_in_a_row() {
    auto ui = std::make_shared<FIARConsoleUI>();
    auto board = std::make_shared<FIARBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_5x5() {
    auto ui = std::make_shared<XO_5x5_ConsoleUI>();
    auto board = std::make_shared<XO_5x5_board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_word() {
    auto ui = std::make_shared<Word_ConsoleUI>();
    auto board = std::make_shared<Word_board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_misere() {
    auto ui = std::make_shared<MisereConsoleUI>();
    auto board = std::make_shared<MisereBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_diamond() {
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_4x4() {
    auto ui = std::make_shared<Game7ConsoleUI>();
    auto board = std::make_shared<Game7Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_pyramid() {
    auto ui = std::make_shared<PyramidConsoleUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_numerical() {
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<numerical_board>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_infinity() {
    auto ui = std::make_shared<Infinity_ConsoleUI>();
    auto board = std::make_shared<Infinity_board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_memory() {
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {

    while (true) {

        std::cout << "\n================================\n";
        std::cout << "       FCAI BOARD GAMES\n";
        std::cout << "================================\n";

        std::cout << "1. Classic XO\n";
        std::cout << "2. SUS\n";
        std::cout << "3. Four in a Row\n";
        std::cout << "4. 5x5 Tic-Tac-Toe\n";
        std::cout << "5. Word Tic-Tac-Toe\n";
        std::cout << "6. Misere Tic-Tac-Toe\n";
        std::cout << "7. Diamond Tic-Tac-Toe\n";
        std::cout << "8. 4x4 Tic-Tac-Toe\n";
        std::cout << "9. Pyramid Tic-Tac-Toe\n";
        std::cout << "10. Numerical Tic-Tac-Toe\n";
        std::cout << "11. Infinity Tic-Tac-Toe\n";
        std::cout << "12. Memory Tic-Tac-Toe\n";
        std::cout << "0. Exit\n";

        std::cout << "\nChoose a game: ";

        int choice;

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(),
                '\n'
            );
            std::cout << "Invalid input. Try again.\n";
            continue;
        }

        switch (choice) {

        case 1:
            play_xo();
            break;

        case 2:
            play_sus();
            break;

        case 3:
            play_four_in_a_row();
            break;

        case 4:
            play_5x5();
            break;

        case 5:
            play_word();
            break;

        case 6:
            play_misere();
            break;

        case 7:
            play_diamond();
            break;

        case 8:
            play_4x4();
            break;

        case 9:
            play_pyramid();
            break;

        case 10:
            play_numerical();
            break;

        case 11:
            play_infinity();
            break;

        case 12:
            play_memory();
            break;

        case 0:
            std::cout << "Thank you for playing!\n";
            return 0;

        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }

    return 0;
}