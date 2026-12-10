#include "FiveByFive_Game.h"
#include <iostream>
#include <limits>

using namespace std;

FiveByFive_Board::FiveByFive_Board()
    : bgf::Board<char>(5, 5, BLANK) {}

bool FiveByFive_Board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK || (sym != 'X' && sym != 'O')) {
        return false;
    }

    board[x][y] = sym;
    n_moves++;
    return true;
}

int FiveByFive_Board::count_three_in_a_row(char sym) const {
    int count = 0;
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (c <= 2 && board[r][c] == sym && board[r][c+1] == sym && board[r][c+2] == sym) count++;
            if (r <= 2 && board[r][c] == sym && board[r+1][c] == sym && board[r+2][c] == sym) count++;
            if (r <= 2 && c <= 2 && board[r][c] == sym && board[r+1][c+1] == sym && board[r+2][c+2] == sym) count++;
            if (r <= 2 && c >= 2 && board[r][c] == sym && board[r+1][c-1] == sym && board[r+2][c-2] == sym) count++;
        }
    }
    return count;
}

bool FiveByFive_Board::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;
    char sym = player.get_symbol();
    char opp = (sym == 'X') ? 'O' : 'X';
    return count_three_in_a_row(sym) > count_three_in_a_row(opp);
}

bool FiveByFive_Board::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;
    char sym = player.get_symbol();
    char opp = (sym == 'X') ? 'O' : 'X';
    return count_three_in_a_row(sym) < count_three_in_a_row(opp);
}

bool FiveByFive_Board::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;
    char sym = player.get_symbol();
    char opp = (sym == 'X') ? 'O' : 'X';
    return count_three_in_a_row(sym) == count_three_in_a_row(opp);
}

bool FiveByFive_Board::game_is_over(const bgf::Player<char>& player) const {
    return n_moves >= 24;
}

vector<bgf::Move<char>> FiveByFive_Board::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == BLANK) {
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }
    return moves;
}

FiveByFive_UI::FiveByFive_UI() : bgf::ConsoleUI<char>(3) {}

array<shared_ptr<bgf::Player<char>>, 2> FiveByFive_UI::setup_players() {
    cout << "\n5x5 Tic-Tac-Toe: Most 3-in-a-row sequences after 24 moves wins!\n\n";
    array<shared_ptr<bgf::Player<char>>, 2> players;

    string name1 = prompt_player_name("Player 1 (X)");
    bgf::PlayerType type1 = prompt_player_type("Player 1 (X)");
    players[0] = (type1 == bgf::PlayerType::HUMAN)
        ? make_shared<bgf::Player<char>>(name1, 'X', bgf::PlayerType::HUMAN)
        : make_shared<bgf::RandomPlayer<char>>(name1, 'X');

    string name2 = prompt_player_name("Player 2 (O)");
    bgf::PlayerType type2 = prompt_player_type("Player 2 (O)");
    players[1] = (type2 == bgf::PlayerType::HUMAN)
        ? make_shared<bgf::Player<char>>(name2, 'O', bgf::PlayerType::HUMAN)
        : make_shared<bgf::RandomPlayer<char>>(name2, 'O');

    return players;
}

optional<bgf::Move<char>> FiveByFive_UI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol() << ") enter row and col (0 to 4): ";
    while (true) {
        if (!(cin >> x >> y)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Enter two numbers (x y): ";
            continue;
        }
        if (x < 0 || x > 4 || y < 0 || y > 4) {
            cout << "x and y must be between 0 and 4. Try again: ";
            continue;
        }
        break;
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}
