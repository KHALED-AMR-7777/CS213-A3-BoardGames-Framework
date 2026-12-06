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

static bool line_sums_to_15(int a, int b, int c) {
    if (a == 0 || b == 0 || c == 0) {
        return false;               
    }
    return (a + b + c == 15);
}

NumericalBoard::NumericalBoard()
    : bgf::Board<int>(3, 3, BLANK), used_numbers(10, false) {
}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int number = move.get_symbol();     

    if (!in_bounds(x, y)) {
        return false;
    }

    if (board[x][y] != BLANK) {
        return false;
    }

    if (number < 1 || number > 9) {
        return false;
    }

    if (used_numbers[number]) {
        return false;
    }

    board[x][y] = number;
    used_numbers[number] = true;
    n_moves++;
    return true;
}

bool NumericalBoard::is_win(const bgf::Player<int>& player) const {
    (void)player;

    for (int i = 0; i < 3; i++) {
        if (line_sums_to_15(board[i][0], board[i][1], board[i][2])) {
            return true;            
        }
        if (line_sums_to_15(board[0][i], board[1][i], board[2][i])) {
            return true;           
        }
    }

    if (line_sums_to_15(board[0][0], board[1][1], board[2][2])) {
        return true;
    }
    if (line_sums_to_15(board[0][2], board[1][1], board[2][0])) {
        return true;
    }

    return false;
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}

vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    vector<bgf::Move<int>> moves;

    for (int number = 1; number <= 9; number++) {
        if (used_numbers[number]) {
            continue;
        }

        bool number_is_odd = (number % 2 == 1);
        if (symbol == 1 && !number_is_odd) {
            continue;
        }
        if (symbol == 2 && number_is_odd) {
            continue;
        }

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

NumericalConsoleUI::NumericalConsoleUI()
    : bgf::ConsoleUI<int>(3) {
}

array<shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    cout << "\nPlayer 1 plays the ODD numbers (1, 3, 5, 7, 9).\n"
         << "Player 2 plays the EVEN numbers (2, 4, 6, 8).\n"
         << "Make a line (row, column or diagonal) that sums to 15 to win!\n\n";

    array<shared_ptr<bgf::Player<int>>, 2> players;

    string name1 = prompt_player_name("Player 1 (Odd)");
    bgf::PlayerType type1 = prompt_player_type("Player 1 (Odd)");

    if (type1 == bgf::PlayerType::HUMAN) {
        players[0] = make_shared<bgf::Player<int>>(name1, 1, bgf::PlayerType::HUMAN);
    } else {
        players[0] = make_shared<bgf::RandomPlayer<int>>(name1, 1);
    }

    string name2 = prompt_player_name("Player 2 (Even)");
    bgf::PlayerType type2 = prompt_player_type("Player 2 (Even)");

    if (type2 == bgf::PlayerType::HUMAN) {
        players[1] = make_shared<bgf::Player<int>>(name2, 2, bgf::PlayerType::HUMAN);
    } else {
        players[1] = make_shared<bgf::RandomPlayer<int>>(name2, 2);
    }

    return players;
}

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
        if (!(cin >> x >> y >> number)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Enter three numbers (x y number): ";
            continue;
        }

        if (x < 0 || x > 2 || y < 0 || y > 2) {
            cout << "x and y must be between 0 and 2. Try again: ";
            continue;
        }

        if (number < 1 || number > 9) {
            cout << "The number must be between 1 and 9. Try again: ";
            continue;
        }

        bool number_is_odd = (number % 2 == 1);
        if (number_is_odd != is_odd_player) {
            if (is_odd_player) {
                cout << "You must choose an odd number (1, 3, 5, 7, 9). Try again: ";
            } else {
                cout << "You must choose an even number (2, 4, 6, 8). Try again: ";
            }
            continue;
        }

        break;      
    }

    return bgf::Move<int>(x, y, number);
}
