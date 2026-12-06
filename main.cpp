//
// main.cpp  -  FCAI Board Games Menu
//
// This file only does 3 things:
//   1) shows the menu
//   2) reads the user's choice
//   3) starts the chosen game
//
// Every game is started the same way (that is the point of the framework):
//   - create the UI      (input / output)
//   - create the Board   (the rules)
//   - ask the UI for the 2 players
//   - give all of them to the GameEngine and call run()
//
#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Numerical_Game.h"
#include "Memory_Game.h"
#include <iostream>
#include <limits>
#include <memory>

// ----------------------------------------------------------------------
//  One small function for each game
// ----------------------------------------------------------------------

// Classic X-O  (board of char)
void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// Numerical Tic-Tac-Toe  (board of int)
void play_numerical() {
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

// Memory Tic-Tac-Toe  (board of char)
void play_memory() {
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// ----------------------------------------------------------------------
//  Show the menu
// ----------------------------------------------------------------------
void show_menu() {
    std::cout << "\n==============================\n"
              << "     FCAI Board Games Menu\n"
              << "==============================\n"
              << "1. Classic X-O (3x3)\n"
              << "2. Numerical Tic-Tac-Toe\n"
              << "3. Memory Tic-Tac-Toe\n"
              << "0. Exit\n"
              << "Choose a game: ";
}

// ----------------------------------------------------------------------
//  main: show the menu again and again until the user chooses 0
// ----------------------------------------------------------------------
int main() {
    while (true) {
        show_menu();

        int choice;

        // The user typed something that is not a number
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
            case 1:
                play_xo();
                break;
            case 2:
                play_numerical();
                break;
            case 3:
                play_memory();
                break;
            default:
                std::cout << "Invalid choice. Try again.\n";
                break;
        }
    }

    return 0;
}
