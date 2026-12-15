//
// Created by DELL on 12/13/2026.
//

#include "FourByFour_Game.h"
#include <bits/stdc++.h>
using namespace std;
#include "BoardGame_Framework.h"

FourByFourBoard::FourByFourBoard() : bgf::Board<char>(4,4,BLANK) {
    board[0][0] = 'O'; board[0][1] = 'X'; board[0][2] = 'O'; board[0][3] = 'X';

    board[3][0] = 'X'; board[3][1] = 'O'; board[3][2] = 'X'; board[3][3] = 'O';
};

bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
    if (!move.has_origin()) {
        return false;
    }

    auto orig = *move.get_origin();
    int fx = orig.first;
    int fy = orig.second;
    int tx = move.get_x();
    int ty = move.get_y();
    char sym = move.get_symbol();

    if ((in_bounds(fx,fy) && in_bounds(tx,ty) &&
        board[fy][fx] == sym
        && board[tx][ty] == BLANK
        && (abs(tx - fx) +abs(ty - fy) == 1))) {

        board[fx][fy] = BLANK;
        board[tx][ty] = sym;
        n_moves++;
        return true;
    }
    else {
        return false;
    }

}

bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
    char sym = player.get_symbol();

    for (int r = 0; r < 4; ++r) {
        if ((board[r][0] == sym && board[r][1] == sym && board[r][2] == sym) ||
            (board[r][1] == sym && board[r][2] == sym && board[r][3] == sym)) {
            return true;
            }
    }

    for (int c = 0; c < 4; ++c) {
        if ((board[0][c] == sym && board[1][c] == sym && board[2][c] == sym) ||
            (board[1][c] == sym && board[2][c] == sym && board[3][c] == sym)) {
            return true;
            }
    }

    if ((board[0][0] == sym && board[1][1] == sym && board[2][2] == sym) ||
        (board[1][1] == sym && board[2][2] == sym && board[3][3] == sym) ||
        (board[0][3] == sym && board[1][2] == sym && board[2][1] == sym) ||
        (board[1][2] == sym && board[2][1] == sym && board[3][0] == sym)) {
        return true;
        }

    return false;
}


bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const {
    if (is_win(player)) {
        return false;
    }
    return get_valid_moves(player.get_symbol()).empty() || n_moves >= 100;
}

vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};

    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            if (board[r][c] != symbol) {
                continue;
            }
            for (int i = 0; i < 4; ++i) {
                int nr = r + dr[i];
                int nc = c + dc[i];
                if (in_bounds(nr, nc) && board[nr][nc] == BLANK) {
                    moves.emplace_back(nr, nc, symbol, r, c);
                }
            }
        }
    }

    return moves;
}


FourByFourConsoleUI::FourByFourConsoleUI() : bgf::ConsoleUI<char>(3) {}

array<std::shared_ptr<bgf::Player<char>>, 2> FourByFourConsoleUI::setup_players() {
    array<std::shared_ptr<bgf::Player<char>>, 2> players;
    players[0] = std::make_shared<bgf::Player<char>>("Player 1", 'X', bgf::PlayerType::HUMAN);
    players[1] = std::make_shared<bgf::Player<char>>("Player 2", 'O', bgf::PlayerType::HUMAN);
    return players;
}

optional<bgf::Move<char>> FourByFourConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int fx = 0, fy = 0, tx = 0, ty = 0;
    cout << player.get_name() << " (" << player.get_symbol()
              << ") enter move (from_row from_col to_row to_col): ";
    if (!(cin >> fx >> fy >> tx >> ty)) {
        return std::nullopt;
    }
    return bgf::Move<char>(tx, ty, player.get_symbol(), fx, fy);
}




