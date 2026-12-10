#include "Word_Game.h"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>

using namespace std;

string Word_Board::normalize_word(const string& word) {
    string res;
    for (unsigned char ch : word) {
        if (isalpha(ch)) {
            res.push_back(static_cast<char>(toupper(ch)));
        }
    }
    return res;
}

void Word_Board::load_dictionary(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        return;
    }

    string line;
    while (file >> line) {
        string clean = normalize_word(line);
        if (clean.size() == 3) {
            dictionary.insert(clean);
        }
    }
}

Word_Board::Word_Board(const string& dict_file)
    : bgf::Board<char>(3, 3, BLANK) {
    load_dictionary(dict_file);
}

bool Word_Board::is_valid_word(const string& word) const {
    if (word.size() != 3) return false;
    for (char ch : word) {
        if (!isalpha(static_cast<unsigned char>(ch))) {
            return false;
        }
    }
    return dictionary.find(normalize_word(word)) != dictionary.end();
}

bool Word_Board::has_winning_word() const {
    for (int i = 0; i < 3; ++i) {
        // Rows (left-to-right and right-to-left)
        string row_lr = {board[i][0], board[i][1], board[i][2]};
        string row_rl = {board[i][2], board[i][1], board[i][0]};
        if (is_valid_word(row_lr) || is_valid_word(row_rl)) {
            return true;
        }

        // Columns (top-to-bottom and bottom-to-top)
        string col_tb = {board[0][i], board[1][i], board[2][i]};
        string col_bt = {board[2][i], board[1][i], board[0][i]};
        if (is_valid_word(col_tb) || is_valid_word(col_bt)) {
            return true;
        }
    }

    // Main diagonal
    string d1_fwd = {board[0][0], board[1][1], board[2][2]};
    string d1_rev = {board[2][2], board[1][1], board[0][0]};
    if (is_valid_word(d1_fwd) || is_valid_word(d1_rev)) {
        return true;
    }

    // Anti-diagonal
    string d2_fwd = {board[0][2], board[1][1], board[2][0]};
    string d2_rev = {board[2][0], board[1][1], board[0][2]};
    if (is_valid_word(d2_fwd) || is_valid_word(d2_rev)) {
        return true;
    }

    return false;
}

bool Word_Board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char ch = static_cast<char>(toupper(static_cast<unsigned char>(move.get_symbol())));

    if (!in_bounds(x, y) || board[x][y] != BLANK || !isalpha(static_cast<unsigned char>(ch))) {
        return false;
    }

    board[x][y] = ch;
    n_moves++;
    return true;
}

bool Word_Board::is_win(const bgf::Player<char>& player) const {
    (void)player;
    return has_winning_word();
}

bool Word_Board::is_lose(const bgf::Player<char>& player) const {
    (void)player;
    return false;
}

bool Word_Board::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

bool Word_Board::game_is_over(const bgf::Player<char>& player) const {
    return is_win(player) || is_draw(player);
}

vector<bgf::Move<char>> Word_Board::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    char ch = (isalpha(static_cast<unsigned char>(symbol)))
                  ? static_cast<char>(toupper(static_cast<unsigned char>(symbol)))
                  : 'A';

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.push_back(bgf::Move<char>(i, j, ch));
            }
        }
    }
    return moves;
}

Word_UI::Word_UI() : bgf::ConsoleUI<char>(3) {}

array<shared_ptr<bgf::Player<char>>, 2> Word_UI::setup_players() {
    cout << "\nWord Tic-Tac-Toe: Form a valid 3-letter word from dic.txt in any row, col, or diagonal!\n\n";
    array<shared_ptr<bgf::Player<char>>, 2> players;

    string name1 = prompt_player_name("Player 1");
    bgf::PlayerType type1 = prompt_player_type("Player 1");
    players[0] = (type1 == bgf::PlayerType::HUMAN)
        ? make_shared<bgf::Player<char>>(name1, 'A', bgf::PlayerType::HUMAN)
        : make_shared<bgf::RandomPlayer<char>>(name1, 'A');

    string name2 = prompt_player_name("Player 2");
    bgf::PlayerType type2 = prompt_player_type("Player 2");
    players[1] = (type2 == bgf::PlayerType::HUMAN)
        ? make_shared<bgf::Player<char>>(name2, 'B', bgf::PlayerType::HUMAN)
        : make_shared<bgf::RandomPlayer<char>>(name2, 'B');

    return players;
}

optional<bgf::Move<char>> Word_UI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;

    cout << "\n" << player.get_name() << " enter row, col (0 to 2) and a letter (A-Z): ";
    while (true) {
        if (!(cin >> x >> y >> letter)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Enter row, col, and a letter (e.g. 0 1 C): ";
            continue;
        }

        if (x < 0 || x > 2 || y < 0 || y > 2) {
            cout << "Row and col must be between 0 and 2. Try again: ";
            continue;
        }

        if (!isalpha(static_cast<unsigned char>(letter))) {
            cout << "Please enter a valid English letter (A-Z). Try again: ";
            continue;
        }

        break;
    }

    return bgf::Move<char>(x, y, static_cast<char>(toupper(static_cast<unsigned char>(letter))));
}
