//
// Numerical Tic-Tac-Toe (3x3)  -  simple version
//
// Rules:
//   - Player 1 plays the ODD numbers  (1, 3, 5, 7, 9)
//   - Player 2 plays the EVEN numbers (2, 4, 6, 8)
//   - Each number can be used only once.
//   - The first player who makes a line (row, column or diagonal)
//     of three numbers that add up to exactly 15 wins.
//
// How we use the framework's Move<int>:
//   - The player's symbol (1 or 2) only tells us WHO the player is
//     (1 = odd player, 2 = even player).
//   - The number written on the board is the "symbol" inside the Move.
//
#include "Numerical_Game.h"

// ======================================================================
//  Helper (not part of the class): checks ONE line of three cells.
//  A line wins when all 3 cells are filled and their sum is 15.
//  (0 means the cell is empty.)
// ======================================================================
static bool line_sums_to_15(int a, int b, int c) {
    if (a == 0 || b == 0 || c == 0) {
        return false;               // the line is not full yet
    }
    return (a + b + c == 15);
}

// ======================================================================
//  NumericalBoard  (the RULES of the game)
// ======================================================================

// Make a 3x3 board filled with BLANK (0).
// used_numbers has 10 places (index 0..9); index k is true when number k was already played.
NumericalBoard::NumericalBoard()
    : bgf::Board<int>(3, 3, BLANK), used_numbers(10, false) {
}

// Try to apply a move. Return false if the move is not allowed.
bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int number = move.get_symbol();     // the number the player wants to write

    // 1) The cell must be inside the board
    if (!in_bounds(x, y)) {
        return false;
    }

    // 2) The cell must be empty
    if (board[x][y] != BLANK) {
        return false;
    }

    // 3) The number must be between 1 and 9
    if (number < 1 || number > 9) {
        return false;
    }

    // 4) The number must not be used before
    if (used_numbers[number]) {
        return false;
    }

    // Everything is fine: write the number and remember it
    board[x][y] = number;
    used_numbers[number] = true;
    n_moves++;
    return true;
}

// Is there any line that sums to 15?
// (The engine asks this right after each move, so the line must belong to the player who just played.)
bool NumericalBoard::is_win(const bgf::Player<int>& player) const {
    // The player is not needed here: any completed line wins for whoever just moved.
    (void)player;

    // Check the 3 rows and the 3 columns
    for (int i = 0; i < 3; i++) {
        if (line_sums_to_15(board[i][0], board[i][1], board[i][2])) {
            return true;            // row i
        }
        if (line_sums_to_15(board[0][i], board[1][i], board[2][i])) {
            return true;            // column i
        }
    }

    // Check the 2 diagonals
    if (line_sums_to_15(board[0][0], board[1][1], board[2][2])) {
        return true;
    }
    if (line_sums_to_15(board[0][2], board[1][1], board[2][0])) {
        return true;
    }

    return false;
}

// Draw = the board is full (9 moves) and nobody won
bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}

// All the moves this player can make now (used by the random computer player).
// symbol: 1 = odd player, 2 = even player
vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    vector<bgf::Move<int>> moves;

    for (int number = 1; number <= 9; number++) {
        // skip numbers that are already on the board
        if (used_numbers[number]) {
            continue;
        }

        // skip numbers that do not belong to this player
        bool number_is_odd = (number % 2 == 1);
        if (symbol == 1 && !number_is_odd) {
            continue;
        }
        if (symbol == 2 && number_is_odd) {
            continue;
        }

        // this number can go in any empty cell
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < columns; j++) {
                if (board[i][j] == BLANK) {
                    moves.push_back(bgf::Move<int>(i, j, number));
                }
            }
        }
    }

    return moves;
}

// ======================================================================
//  NumericalConsoleUI  (the INPUT / OUTPUT of the game)
// ======================================================================

NumericalConsoleUI::NumericalConsoleUI()
    : bgf::ConsoleUI<int>(3) {
}

// Ask for the two players (name + type) and create them.
array<shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    cout << "\nPlayer 1 plays the ODD numbers (1, 3, 5, 7, 9).\n"
         << "Player 2 plays the EVEN numbers (2, 4, 6, 8).\n"
         << "Make a line (row, column or diagonal) that sums to 15 to win!\n\n";

    array<shared_ptr<bgf::Player<int>>, 2> players;

    // ----- Player 1 (odd, symbol = 1) -----
    string name1 = prompt_player_name("Player 1 (Odd)");
    bgf::PlayerType type1 = prompt_player_type("Player 1 (Odd)");

    if (type1 == bgf::PlayerType::HUMAN) {
        players[0] = make_shared<bgf::Player<int>>(name1, 1, bgf::PlayerType::HUMAN);
    } else {
        // RANDOM or AI: this game has no smart AI, so both use the random computer
        players[0] = make_shared<bgf::RandomPlayer<int>>(name1, 1);
    }

    // ----- Player 2 (even, symbol = 2) -----
    string name2 = prompt_player_name("Player 2 (Even)");
    bgf::PlayerType type2 = prompt_player_type("Player 2 (Even)");

    if (type2 == bgf::PlayerType::HUMAN) {
        players[1] = make_shared<bgf::Player<int>>(name2, 2, bgf::PlayerType::HUMAN);
    } else {
        players[1] = make_shared<bgf::RandomPlayer<int>>(name2, 2);
    }

    return players;
}

// Read one move from a human player: x y number
optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
    bool is_odd_player = (player.get_symbol() == 1);

    cout << "\n" << player.get_name();
    if (is_odd_player) {
        cout << " (odd numbers: 1 3 5 7 9)";
    } else {
        cout << " (even numbers: 2 4 6 8)";
    }
    cout << "\nEnter x y and the number (x, y from 0 to 2): ";

    int x, y, number;

    while (true) {
        // The user typed something that is not three numbers
        if (!(cin >> x >> y >> number)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Enter three numbers (x y number): ";
            continue;
        }

        // x and y must be inside the board
        if (x < 0 || x > 2 || y < 0 || y > 2) {
            cout << "x and y must be between 0 and 2. Try again: ";
            continue;
        }

        // the number must be between 1 and 9
        if (number < 1 || number > 9) {
            cout << "The number must be between 1 and 9. Try again: ";
            continue;
        }

        // the number must belong to this player (odd for player 1, even for player 2)
        bool number_is_odd = (number % 2 == 1);
        if (number_is_odd != is_odd_player) {
            if (is_odd_player) {
                cout << "You must choose an odd number (1, 3, 5, 7, 9). Try again: ";
            } else {
                cout << "You must choose an even number (2, 4, 6, 8). Try again: ";
            }
            continue;
        }

        break;      // the input is good
    }

    // The board will check that the cell is empty and the number is not used before.
    return bgf::Move<int>(x, y, number);
}
