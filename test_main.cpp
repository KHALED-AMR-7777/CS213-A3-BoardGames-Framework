#include "FourByFour_Game.h"
#include "Pyramid_Game.h"
#include <array>
#include <iostream>
#include <memory>

int main() {
    int choice = 0;
    std::cout << "1. 4x4 Tic-Tac-Toe\n";
    std::cout << "2. Pyramid Tic-Tac-Toe\n";
    std::cout << "Choose game: ";
    std::cin >> choice;

    if (choice == 1) {
        auto board = std::make_shared<FourByFourBoard>();
        auto ui = std::make_shared<FourByFourConsoleUI>();
        auto players = ui->setup_players();
        bgf::GameEngine<char> engine(board, players, ui);
        engine.run();
    } else if (choice == 2) {
        auto board = std::make_shared<PyramidBoard>();
        auto ui = std::make_shared<PyramidConsoleUI>();
        auto players = ui->setup_players();
        bgf::GameEngine<char> engine(board, players, ui);
        engine.run();
    } else {
        std::cout << "Invalid choice.\n";
    }

    return 0;
}