//
// Created by DELL on 12/4/2026.
//
#pragma once
#ifndef XO_GAME_NUMERICAL_GAME_H
#define XO_GAME_NUMERICAL_GAME_H
#include <bits/stdc++.h>
using namespace std;
#include "BoardGame_Framework.h"

class NumericalBoard : public bgf::Board<int>{


    public:
    NumericalBoard();

    bool update_board(const bgf::Move<int> &move) override;

    bool is_win(const bgf::Player<int> &player) const override;

    bool is_draw(const bgf::Player<int>& player) const override;

    vector<bgf::Move<int>> get_valid_moves(int symbol) const override;

    private:
    static  constexpr int BLANK = 0;
    vector<bool> used_numbers;


};

class NumericalConsoleUI : public bgf::ConsoleUI<int> {
    public:
    NumericalConsoleUI();
    array<shared_ptr<bgf::Player<int>>, 2> setup_players() override;
    optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;


};

#endif //XO_GAME_NUMERICAL_GAME_H