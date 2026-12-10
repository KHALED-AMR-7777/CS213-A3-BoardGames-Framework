#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "FiveByFive_Game.h"
#include "Word_Game.h"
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

int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. Classic X-O (3x3)\n"
            << "2. 5x5 Tic-Tac-Toe\n"
            << "3. Word Tic-Tac-Toe\n"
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
            play_five_by_five();
            break;
        case 3:
            play_word_game();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}
