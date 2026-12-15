//
// Created by DELL on 12/14/2026.
//

#include "Pyramid_Game.h"
#include <iostream>

PyramidBoard::PyramidBoard() : bgf::Board<char>(3, 5, BLANK) {
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (!is_pyramid_cell(r, c)) {
                board[r][c] = BLOCKED;
            }
        }
    }
}

bool PyramidBoard::is_pyramid_cell(int r, int c) const {
    if (!in_bounds(r, c)) {
        return false;
    }
    if (r == 0) {
        return c == 2;
    }
    if (r == 1) {
        return c >= 1 && c <= 3;
    }
    return c >= 0 && c <= 4;
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char sym = move.get_symbol();

    if (!is_pyramid_cell(r, c) || board[r][c] != BLANK) {
        return false;
    }

    board[r][c] = sym;
    n_moves++;
    return true;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    if (board[1][1] == s && board[1][2] == s && board[1][3] == s) return true;
    if (board[2][0] == s && board[2][1] == s && board[2][2] == s) return true;
    if (board[2][1] == s && board[2][2] == s && board[2][3] == s) return true;
    if (board[2][2] == s && board[2][3] == s && board[2][4] == s) return true;
    if (board[0][2] == s && board[1][2] == s && board[2][2] == s) return true;
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s) return true;
    if (board[0][2] == s && board[1][3] == s && board[2][4] == s) return true;

    return false;
}

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
    if (is_win(player)) {
        return false;
    }
    return n_moves >= 9;
}

std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (is_pyramid_cell(r, c) && board[r][c] == BLANK) {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}

PyramidConsoleUI::PyramidConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> PyramidConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    players[0] = std::make_shared<bgf::Player<char>>("Player 1", 'X', bgf::PlayerType::HUMAN);
    players[1] = std::make_shared<bgf::Player<char>>("Player 2", 'O', bgf::PlayerType::HUMAN);
    return players;
}

std::optional<bgf::Move<char>> PyramidConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r = 0, c = 0;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << ") enter row (0..2) and col (0..4): ";
    if (!(std::cin >> r >> c)) {
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}