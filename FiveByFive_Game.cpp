#include "FiveByFive_Game.h"
#include <iostream>
#include <limits>

using namespace std;

// ================= Board =================

FiveByFive_Board::FiveByFive_Board()
    : bgf::Board<char>(5, 5, BLANK) {
}

bool FiveByFive_Board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK ||
        (sym != 'X' && sym != 'O')) {
        return false;
    }

    board[x][y] = sym;
    n_moves++;

    return true;
}

// Count three consecutive symbols

int FiveByFive_Board::count_three_in_a_row(char sym) const {
    int count = 0;

    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 5; c++) {

            if (c <= 2 && board[r][c] == sym &&
                board[r][c+1] == sym && board[r][c+2] == sym)
                count++;

            if (r <= 2 && board[r][c] == sym &&
                board[r+1][c] == sym && board[r+2][c] == sym)
                count++;

            if (r <= 2 && c <= 2 && board[r][c] == sym &&
                board[r+1][c+1] == sym && board[r+2][c+2] == sym)
                count++;

            if (r <= 2 && c >= 2 && board[r][c] == sym &&
                board[r+1][c-1] == sym && board[r+2][c-2] == sym)
                count++;
        }
    }

    return count;
}

// Check winner

bool FiveByFive_Board::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 24)
        return false;

    char sym = player.get_symbol();
    char opp = (sym == 'X') ? 'O' : 'X';

    return count_three_in_a_row(sym) >
           count_three_in_a_row(opp);
}

// Check loser

bool FiveByFive_Board::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < 24)
        return false;

    char sym = player.get_symbol();
    char opp = (sym == 'X') ? 'O' : 'X';

    return count_three_in_a_row(sym) <
           count_three_in_a_row(opp);
}

// Check draw

bool FiveByFive_Board::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < 24)
        return false;

    char sym = player.get_symbol();
    char opp = (sym == 'X') ? 'O' : 'X';

    return count_three_in_a_row(sym) ==
           count_three_in_a_row(opp);
}

// Get empty cells

vector<bgf::Move<char>> FiveByFive_Board::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (board[i][j] == BLANK) {
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }

    return moves;
}


// ================= Smart AI =================

// Count completed three-in-a-row sequences in a matrix

static int count_sequences(const vector<vector<char>>& b, char sym) {
    int count = 0;

    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 5; c++) {

            if (c <= 2 && b[r][c] == sym &&
                b[r][c+1] == sym && b[r][c+2] == sym)
                count++;

            if (r <= 2 && b[r][c] == sym &&
                b[r+1][c] == sym && b[r+2][c] == sym)
                count++;

            if (r <= 2 && c <= 2 && b[r][c] == sym &&
                b[r+1][c+1] == sym && b[r+2][c+2] == sym)
                count++;

            if (r <= 2 && c >= 2 && b[r][c] == sym &&
                b[r+1][c-1] == sym && b[r+2][c-2] == sym)
                count++;
        }
    }

    return count;
}

// Count possible three-in-a-row threats

static int count_threats(const vector<vector<char>>& b, char sym) {
    int count = 0;

    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 5; c++) {

            // Horizontal
            if (c <= 2 &&
                ((b[r][c] == sym) + (b[r][c+1] == sym) +
                 (b[r][c+2] == sym) == 2) &&
                ((b[r][c] == ' ') + (b[r][c+1] == ' ') +
                 (b[r][c+2] == ' ') == 1))
                count++;

            // Vertical
            if (r <= 2 &&
                ((b[r][c] == sym) + (b[r+1][c] == sym) +
                 (b[r+2][c] == sym) == 2) &&
                ((b[r][c] == ' ') + (b[r+1][c] == ' ') +
                 (b[r+2][c] == ' ') == 1))
                count++;

            // Diagonal
            if (r <= 2 && c <= 2 &&
                ((b[r][c] == sym) + (b[r+1][c+1] == sym) +
                 (b[r+2][c+2] == sym) == 2) &&
                ((b[r][c] == ' ') + (b[r+1][c+1] == ' ') +
                 (b[r+2][c+2] == ' ') == 1))
                count++;

            // Reverse diagonal
            if (r <= 2 && c >= 2 &&
                ((b[r][c] == sym) + (b[r+1][c-1] == sym) +
                 (b[r+2][c-2] == sym) == 2) &&
                ((b[r][c] == ' ') + (b[r+1][c-1] == ' ') +
                 (b[r+2][c-2] == ' ') == 1))
                count++;
        }
    }

    return count;
}

FiveByFive_SmartPlayer::FiveByFive_SmartPlayer(
    string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

optional<bgf::Move<char>> FiveByFive_SmartPlayer::choose_move() {

    const bgf::Board<char>* board = get_board_ptr();

    if (!board)
        return nullopt;

    vector<bgf::Move<char>> moves =
        board->get_valid_moves(this->symbol);

    if (moves.empty())
        return nullopt;

    char opponent = (this->symbol == 'X') ? 'O' : 'X';

    int best_score = -100000;
    optional<bgf::Move<char>> best_move;

    for (const auto& move : moves) {

        vector<vector<char>> temp = board->get_board_matrix();

        temp[move.get_x()][move.get_y()] = this->symbol;

        int my_sequences = count_sequences(temp, this->symbol);
        int opponent_sequences = count_sequences(temp, opponent);

        int my_threats = count_threats(temp, this->symbol);
        int opponent_threats = count_threats(temp, opponent);

        int score = my_sequences * 100
                  + my_threats * 10
                  - opponent_sequences * 100
                  - opponent_threats * 20;

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}


// ================= UI =================

FiveByFive_UI::FiveByFive_UI()
    : bgf::ConsoleUI<char>(3) {
}

array<shared_ptr<bgf::Player<char>>, 2>
FiveByFive_UI::setup_players() {

    cout << "\n5x5 Tic-Tac-Toe: Most 3-in-a-row sequences after 24 moves wins!\n";

    auto create_player = [](string name, char symbol,
                            bgf::PlayerType type)
        -> shared_ptr<bgf::Player<char>> {

        if (type == bgf::PlayerType::HUMAN)
            return make_shared<bgf::Player<char>>(name, symbol, type);

        if (type == bgf::PlayerType::RANDOM)
            return make_shared<bgf::RandomPlayer<char>>(name, symbol);

        return make_shared<FiveByFive_SmartPlayer>(name, symbol);
    };

    string name1 = prompt_player_name("Player 1 (X)");
    bgf::PlayerType type1 = prompt_player_type("Player 1 (X)");

    string name2 = prompt_player_name("Player 2 (O)");
    bgf::PlayerType type2 = prompt_player_type("Player 2 (O)");

    return {
        create_player(name1, 'X', type1),
        create_player(name2, 'O', type2)
    };
}

// Get human move

optional<bgf::Move<char>>
FiveByFive_UI::get_human_move(const bgf::Player<char>& player) {

    int x, y;

    cout << "\n" << player.get_name()
         << " (" << player.get_symbol()
         << ") enter row and col (0 to 4): ";

    while (true) {

        if (!(cin >> x >> y)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Invalid input. Enter two numbers: ";
            continue;
        }

        if (x < 0 || x > 4 || y < 0 || y > 4) {
            cout << "Numbers must be between 0 and 4: ";
            continue;
        }

        break;
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
