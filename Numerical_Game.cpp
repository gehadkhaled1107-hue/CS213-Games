#include "Numerical_Game.h"
#include <string>
#include <limits>

NumericalConsoleUI::NumericalConsoleUI()
    : bgf::ConsoleUI<int>(3) {
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, int symbol) -> std::shared_ptr<bgf::Player<int>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        while (type == bgf::PlayerType::AI) {
            display_message("COMING SOON, please Choose another type");
            type = prompt_player_type(label);
        }

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player 1", 1),
        create_player("Player 2", 2)
    };
}


std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
    int row, column , num;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter row and column (0 to 2) and number (1 to 9): ";

    while (!(std::cin >> row >> column >> num) || row < 0 || row > 2 || column < 0 || column > 2 || (num < 1 || num > 9) ) {
        if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input type. Please enter an integer number\n";
        }
        else if (row < 0 || row > 2 || column < 0 || column > 2) {
            std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
        }
        else if (num < 1 || num > 9) {
            std::cout << "Invalid input. Please enter number between 1 and 9: ";
        }
    }
    return bgf::Move<int>(row, column, num);
}