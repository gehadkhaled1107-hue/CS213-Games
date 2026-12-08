#include "MemoryConsoleUI.h"
#include "MemoryBoard.h"

#include <iostream>
#include <limits>

MemoryConsoleUI::MemoryConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
MemoryConsoleUI::setup_players() {

    auto create_player = [this](
        const std::string& label,
        char symbol
    ) -> std::shared_ptr<bgf::Player<char>> {

        std::string name = prompt_player_name(label);

        int choice;

        std::cout << "\nChoose " << label << " type:\n";
        std::cout << "1. Human\n";
        std::cout << "2. Random Computer\n";
        std::cout << "Choose: ";

        while (!(std::cin >> choice) ||
               choice < 1 || choice > 2) {

            std::cin.clear();

            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(),
                '\n'
            );

            std::cout << "Invalid choice. Enter 1 or 2: ";
        }

        if (choice == 2) {
            return std::make_shared<bgf::RandomPlayer<char>>(
                name, symbol
            );
        }

        return std::make_shared<bgf::Player<char>>(
            name,
            symbol,
            bgf::PlayerType::HUMAN
        );
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>>
MemoryConsoleUI::get_human_move(
    const bgf::Player<char>& player
) {

    int x, y;

    std::cout << "\n" << player.get_name()
              << " (" << player.get_symbol() << ")"
              << ", enter row and column (0 to 2): ";

    while (!(std::cin >> x >> y) ||
           x < 0 || x > 2 ||
           y < 0 || y > 2) {

        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );

        std::cout << "Invalid input. "
                  << "Enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(
        x, y, player.get_symbol()
    );
}

void play_memory() {

    auto ui = std::make_shared<MemoryConsoleUI>();

    auto board = std::make_shared<MemoryBoard>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(
        board,
        players,
        ui
    );

    game.run();
}