#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Numerical_Game.h"
#include "Memory_Game.h"
#include "FiveByFive_Game.h"
#include "Word_Game.h"
#include "SUS_Game.h"
#include "FourInARow_Game.h"
#include "Infinity_Game.h"
#include "Diamond_Game.h"
#include "Misere_Game.h"
#include "FourByFour_Game.h"
#include "Pyramid_Game.h"
#include <iostream>
#include <limits>
#include <memory>

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_numerical() {
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_memory() {
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_five_by_five() {
    auto ui = std::make_shared<FiveByFive_UI>();
    auto board = std::make_shared<FiveByFive_Board>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_word_game() {
    auto ui = std::make_shared<Word_UI>();
    auto board = std::make_shared<Word_Board>("dic.txt");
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
    auto ui = std::make_shared<FourInARowConsoleUI>();
    auto board = std::make_shared<FourInARowBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_infinity() {
    auto ui = std::make_shared<InfinityConsoleUI>();
    auto board = std::make_shared<InfinityBoard>();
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

void play_misere() {
    auto ui = std::make_shared<MisereConsoleUI>();
    auto board = std::make_shared<MisereBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_by_four() {
    auto ui = std::make_shared<FourByFourConsoleUI>();
    auto board = std::make_shared<FourByFourBoard>();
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

void show_menu() {
    std::cout << "\n==============================\n"
        << "   FCAI Board Games Menu\n"
        << "==============================\n"
        << " 1. Classic X-O (3x3)\n"
        << " 2. Numerical Tic-Tac-Toe\n"
        << " 3. Memory Tic-Tac-Toe\n"
        << " 4. 5x5 Tic-Tac-Toe\n"
        << " 5. Word Tic-Tac-Toe\n"
        << " 6. SUS\n"
        << " 7. Four-in-a-row\n"
        << " 8. Infinity Tic-Tac-Toe\n"
        << " 9. Diamond Tic-Tac-Toe\n"
        << "10. Misere Tic-Tac-Toe\n"
        << "11. 4x4 Tic-Tac-Toe\n"
        << "12. Pyramid Tic-Tac-Toe\n"
        << " 0. Exit\n"
        << "Choose a game: ";
}

int main() {
    while (true) {
        show_menu();

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Please enter a number.\n";
            continue;
        }

        if (choice == 0) {
            std::cout << "Goodbye!\n";
            break;
        }

        switch (choice) {
        case 1: play_xo(); break;
        case 2: play_numerical(); break;
        case 3: play_memory(); break;
        case 4: play_five_by_five(); break;
        case 5: play_word_game(); break;
        case 6: play_sus(); break;
        case 7: play_four_in_a_row(); break;
        case 8: play_infinity(); break;
        case 9: play_diamond(); break;
        case 10: play_misere(); break;
        case 11: play_four_by_four(); break;
        case 12: play_pyramid(); break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}
