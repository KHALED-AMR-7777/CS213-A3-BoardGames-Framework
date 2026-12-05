#include "Memory_Game.h"
#include <iostream>
#include <limits>

using namespace std;

MemoryBoard::MemoryBoard() : bgf::Board<char>(3, 3, BLANK) {}

bool MemoryBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y)) return false;
    if (sym != 'X' && sym != 'O') return false;
    if (board[x][y] != BLANK) return false;

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool MemoryBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();



    for (int i = 0; i < rows; ++i) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s) {
            return true;
        }
    }


    for (int j = 0; j < columns; ++j) {
        if (board[0][j] == s && board[1][j] == s && board[2][j] == s) {
            return true;
        }
    }


    if (board[0][0] == s && board[1][1] == s && board[2][2] == s) {
        return true;
    }
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s) {
        return true;
    }

    return false;
}

bool MemoryBoard::is_draw(const bgf::Player<char>& player) const {
    if (is_win(player)) return false;
    return n_moves >= rows * columns;
}

vector<vector<char>> MemoryBoard::get_display_matrix() const {
    vector<vector<char>> display(rows, vector<char>(columns, BLANK));
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] != BLANK) {
                display[i][j] = HIDDEN;
            }
        }
    }
    return display;
}

vector<bgf::Move<char>> MemoryBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

MemoryConsoleUI::MemoryConsoleUI() : bgf::ConsoleUI<char>(3) {}

array<shared_ptr<bgf::Player<char>>, 2> MemoryConsoleUI::setup_players() {
    string name1 = prompt_player_name("Player 1 (X)");
    string name2 = prompt_player_name("Player 2 (O)");

    auto p1 = make_shared<bgf::Player<char>>(name1, 'X', bgf::PlayerType::HUMAN);
    auto p2 = make_shared<bgf::Player<char>>(name2, 'O', bgf::PlayerType::HUMAN);

    return { p1, p2 };
}

optional<bgf::Move<char>> MemoryConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x = -1, y = -1;
    cout << player.get_name() << " (" << player.get_symbol() << ") enter row and column (0-2): ";
    if (!(cin >> x >> y)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}
