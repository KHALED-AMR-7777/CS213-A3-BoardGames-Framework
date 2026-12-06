//
// Numerical Tic-Tac-Toe (3x3)
// Player 1 plays the ODD numbers (1,3,5,7,9), Player 2 plays the EVEN numbers (2,4,6,8).
// Each number can be used only once. The first player who completes a row, column
// or diagonal of three numbers whose sum is exactly 15 wins.
//
// Convention used by this file:
//   - A player's symbol is 1 (odd player) or 2 (even player). It only identifies the player.
//   - The number actually written on the board is the symbol of the Move (x, y, number).
//
#include "Numerical_Game.h"

// ==================== NumericalBoard ====================

NumericalBoard::NumericalBoard()
    : bgf::Board<int>(3, 3, BLANK), used_numbers(10, false) {
    // used_numbers[k] == true means the number k is already on the board (index 0 is unused)
}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int number = move.get_symbol();

    // The cell must be inside the board and empty
    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    // The number must be between 1 and 9 and not used before
    if (number < 1 || number > 9 || used_numbers[number]) {
        return false;
    }

    board[x][y] = number;
    used_numbers[number] = true;
    ++n_moves;
    return true;
}

bool NumericalBoard::is_win(const bgf::Player<int>& player) const {
    // The player wins when ANY line is full and sums to 15.
    // (We check all lines, because the player who just moved is the only one who can complete it.)
    (void)player;

    // Rows and columns
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] != BLANK && board[i][1] != BLANK && board[i][2] != BLANK &&
            board[i][0] + board[i][1] + board[i][2] == 15) {
            return true;
        }
        if (board[0][i] != BLANK && board[1][i] != BLANK && board[2][i] != BLANK &&
            board[0][i] + board[1][i] + board[2][i] == 15) {
            return true;
        }
    }

    // Diagonals
    if (board[0][0] != BLANK && board[1][1] != BLANK && board[2][2] != BLANK &&
        board[0][0] + board[1][1] + board[2][2] == 15) {
        return true;
    }
    if (board[0][2] != BLANK && board[1][1] != BLANK && board[2][0] != BLANK &&
        board[0][2] + board[1][1] + board[2][0] == 15) {
        return true;
    }

    return false;
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    // The board is full (9 moves) and nobody completed a line that sums to 15
    return n_moves == 9 && !is_win(player);
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    // symbol is the player's identity: 1 = odd numbers, 2 = even numbers
    std::vector<bgf::Move<int>> moves;

    for (int number = 1; number <= 9; ++number) {
        if (used_numbers[number]) continue;

        bool is_odd = (number % 2 == 1);
        if ((symbol == 1 && !is_odd) || (symbol == 2 && is_odd)) continue;

        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < columns; ++j) {
                if (board[i][j] == BLANK) {
                    moves.emplace_back(i, j, number);
                }
            }
        }
    }

    return moves;
}

// ==================== NumericalConsoleUI ====================

NumericalConsoleUI::NumericalConsoleUI()
    : bgf::ConsoleUI<int>(3) {
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, int symbol) -> std::shared_ptr<bgf::Player<int>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
        case bgf::PlayerType::AI:
            // No smart AI for this game, so the "Smart AI" choice falls back to a random computer
            return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    std::cout << "\nPlayer 1 plays the ODD numbers (1, 3, 5, 7, 9).\n"
              << "Player 2 plays the EVEN numbers (2, 4, 6, 8).\n"
              << "Complete a line (row, column or diagonal) that sums to 15 to win!\n\n";

    // Symbol 1 = odd player, symbol 2 = even player
    return {
        create_player("Player 1 (Odd)", 1),
        create_player("Player 2 (Even)", 2)
    };
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
    int x, y, number;
    bool is_odd_player = (player.get_symbol() == 1);

    std::cout << "\n" << player.get_name()
              << (is_odd_player ? " (odd numbers: 1 3 5 7 9)" : " (even numbers: 2 4 6 8)")
              << "\nEnter x y and the number (x, y from 0 to 2): ";

    while (true) {
        if (!(std::cin >> x >> y >> number)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Enter three numbers (x y number): ";
            continue;
        }

        if (x < 0 || x > 2 || y < 0 || y > 2) {
            std::cout << "x and y must be between 0 and 2. Try again: ";
            continue;
        }

        // The number must belong to this player (odd for player 1, even for player 2)
        bool number_is_odd = (number % 2 == 1);
        if (number < 1 || number > 9 || number_is_odd != is_odd_player) {
            std::cout << (is_odd_player ? "You must choose an odd number (1, 3, 5, 7, 9). Try again: "
                                        : "You must choose an even number (2, 4, 6, 8). Try again: ");
            continue;
        }

        break;
    }

    // The number goes inside the Move; the board checks that the cell is empty and the number is unused
    return bgf::Move<int>(x, y, number);
}
