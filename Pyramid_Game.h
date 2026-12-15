//
// Created by DELL on 12/14/2026.
//

#ifndef PYRAMID_GAME_H
#define PYRAMID_GAME_H

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

class PyramidBoard : public bgf::Board<char> {
public:
    PyramidBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

private:
    static constexpr char BLANK = '.';
    static constexpr char BLOCKED = '#';
    bool is_pyramid_cell(int r, int c) const;
};

class PyramidConsoleUI : public bgf::ConsoleUI<char> {
public:
    PyramidConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

#endif