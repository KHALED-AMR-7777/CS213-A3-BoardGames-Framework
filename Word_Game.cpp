
#include "Word_Game.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <random>

using namespace std;


// ==========================================
// Word Board Functions
// ==========================================

// Convert letters to uppercase
string Word_Board::normalize_word(const string& word) {

    string result;

    for (unsigned char ch : word) {

        if (isalpha(ch)) {
            result += static_cast<char>(toupper(ch));
        }
    }

    return result;
}


// Load words from dictionary file
void Word_Board::load_dictionary(const string& filename) {

    ifstream file(filename);

    if (!file.is_open()) {
        cerr << "Error: Could not open " << filename << endl;
        return;
    }

    string word;

    while (file >> word) {

        string clean = normalize_word(word);

        if (clean.size() == 3) {
            dictionary.insert(clean);
        }
    }

    file.close();
}


// Constructor
Word_Board::Word_Board(const string& dict_file)
    : bgf::Board<char>(3, 3, BLANK) {

    load_dictionary(dict_file);
}


// Check if a word exists in dictionary
bool Word_Board::is_valid_word(const string& word) const {

    if (word.size() != 3) {
        return false;
    }

    for (char ch : word) {

        if (!isalpha(static_cast<unsigned char>(ch))) {
            return false;
        }
    }

    return dictionary.find(normalize_word(word)) != dictionary.end();
}


// Check all rows, columns, and diagonals
bool Word_Board::has_winning_word() const {

    // Check rows and columns
    for (int i = 0; i < 3; i++) {

        string row1 = {
            board[i][0],
            board[i][1],
            board[i][2]
        };

        string row2 = {
            board[i][2],
            board[i][1],
            board[i][0]
        };

        string col1 = {
            board[0][i],
            board[1][i],
            board[2][i]
        };

        string col2 = {
            board[2][i],
            board[1][i],
            board[0][i]
        };

        if (is_valid_word(row1) || is_valid_word(row2) ||
            is_valid_word(col1) || is_valid_word(col2)) {

            return true;
        }
    }


    // Main diagonal
    string diagonal1 = {
        board[0][0],
        board[1][1],
        board[2][2]
    };

    string diagonal1_reverse = {
        board[2][2],
        board[1][1],
        board[0][0]
    };


    // Other diagonal
    string diagonal2 = {
        board[0][2],
        board[1][1],
        board[2][0]
    };

    string diagonal2_reverse = {
        board[2][0],
        board[1][1],
        board[0][2]
    };


    if (is_valid_word(diagonal1) ||
        is_valid_word(diagonal1_reverse) ||
        is_valid_word(diagonal2) ||
        is_valid_word(diagonal2_reverse)) {

        return true;
    }

    return false;
}


// Update board with player's letter
bool Word_Board::update_board(const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();

    char ch = static_cast<char>(
        toupper(static_cast<unsigned char>(move.get_symbol()))
    );

    if (!in_bounds(x, y)) {
        return false;
    }

    if (board[x][y] != BLANK) {
        return false;
    }

    if (!isalpha(static_cast<unsigned char>(ch))) {
        return false;
    }

    board[x][y] = ch;

    n_moves++;

    return true;
}


// Check winning condition
bool Word_Board::is_win(const bgf::Player<char>& player) const {

    (void)player;

    return has_winning_word();
}


// No losing condition in this game
bool Word_Board::is_lose(const bgf::Player<char>& player) const {

    (void)player;

    return false;
}


// Check draw condition
bool Word_Board::is_draw(const bgf::Player<char>& player) const {

    return n_moves == 9 && !is_win(player);
}


// Check if game is over
bool Word_Board::game_is_over(const bgf::Player<char>& player) const {

    return is_win(player) || is_draw(player);
}


// Get all possible moves:
// Every empty cell with every letter from A to Z
vector<bgf::Move<char>> Word_Board::get_valid_moves(char symbol) const {

    vector<bgf::Move<char>> moves;

    (void)symbol;

    for (int i = 0; i < rows; i++) {

        for (int j = 0; j < columns; j++) {

            if (board[i][j] == BLANK) {

                for (char ch = 'A'; ch <= 'Z'; ch++) {

                    moves.push_back(
                        bgf::Move<char>(i, j, ch)
                    );
                }
            }
        }
    }

    return moves;
}


// Find a move that creates a winning word
optional<bgf::Move<char>> Word_Board::find_winning_move() const {

    vector<bgf::Move<char>> moves = get_valid_moves('A');

    for (const auto& move : moves) {

        Word_Board temp = *this;

        if (temp.update_board(move) && temp.has_winning_word()) {

            return move;
        }
    }

    return nullopt;
}


// ==========================================
// Smart AI Player
// ==========================================

class Word_SmartPlayer : public bgf::Player<char> {

private:
    mt19937 rng{ random_device{}() };

public:

    Word_SmartPlayer(string name, char symbol)
        : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
    }


    optional<bgf::Move<char>> choose_move() override {

        const bgf::Board<char>* baseBoard = this->get_board_ptr();

        if (!baseBoard) {
            return nullopt;
        }

        const Word_Board* wordBoard =
            dynamic_cast<const Word_Board*>(baseBoard);

        if (!wordBoard) {
            return nullopt;
        }


        // First, try to find a winning move
        optional<bgf::Move<char>> winningMove =
            wordBoard->find_winning_move();

        if (winningMove) {
            return winningMove;
        }


        // If there is no winning move, choose randomly
        vector<bgf::Move<char>> moves =
            wordBoard->get_valid_moves('A');

        if (moves.empty()) {
            return nullopt;
        }

        uniform_int_distribution<int> dist(
            0,
            static_cast<int>(moves.size()) - 1
        );

        return moves[dist(rng)];
    }
};


// ==========================================
// Word UI Functions
// ==========================================

Word_UI::Word_UI()
    : bgf::ConsoleUI<char>(3) {
}


// Setup players
array<shared_ptr<bgf::Player<char>>, 2>
Word_UI::setup_players() {

    cout << "\n";
    cout << "================================\n";
    cout << "       WORD TIC-TAC-TOE\n";
    cout << "================================\n";

    cout << "Make a valid 3-letter word!\n";
    cout << "Words can be formed in rows, columns, or diagonals.\n\n";


    array<shared_ptr<bgf::Player<char>>, 2> players;


    // Player 1
    string name1 = prompt_player_name("Player 1");

    bgf::PlayerType type1 = prompt_player_type("Player 1");


    if (type1 == bgf::PlayerType::HUMAN) {

        players[0] = make_shared<bgf::Player<char>>(
            name1, 'A', type1
        );

    }
    else if (type1 == bgf::PlayerType::RANDOM) {

        players[0] = make_shared<bgf::RandomPlayer<char>>(
            name1, 'A'
        );

    }
    else {

        players[0] = make_shared<Word_SmartPlayer>(
            name1, 'A'
        );
    }


    // Player 2
    string name2 = prompt_player_name("Player 2");

    bgf::PlayerType type2 = prompt_player_type("Player 2");


    if (type2 == bgf::PlayerType::HUMAN) {

        players[1] = make_shared<bgf::Player<char>>(
            name2, 'B', type2
        );

    }
    else if (type2 == bgf::PlayerType::RANDOM) {

        players[1] = make_shared<bgf::RandomPlayer<char>>(
            name2, 'B'
        );

    }
    else {

        players[1] = make_shared<Word_SmartPlayer>(
            name2, 'B'
        );
    }


    return players;
}


// Get human move
optional<bgf::Move<char>>
Word_UI::get_human_move(const bgf::Player<char>& player) {

    int x, y;
    char letter;

    cout << "\n" << player.get_name()
         << ", enter row, column, and letter (example: 0 1 C): ";


    while (true) {

        if (!(cin >> x >> y >> letter)) {

            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

            cout << "Invalid input. Try again: ";

            continue;
        }


        // Check row and column
        if (x < 0 || x > 2 || y < 0 || y > 2) {

            cout << "Row and column must be between 0 and 2. Try again: ";

            continue;
        }


        // Check letter
        if (!isalpha(static_cast<unsigned char>(letter))) {

            cout << "Enter a valid English letter. Try again: ";

            continue;
        }

        break;
    }


    letter = static_cast<char>(
        toupper(static_cast<unsigned char>(letter))
    );

    return bgf::Move<char>(x, y, letter);
}
