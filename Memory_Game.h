
//
// Created by DELL on 12/4/2026.
//
#pragma once
#ifndef XO_GAME_MEMORY_GAME_H
#define XO_GAME_MEMORY_GAME_H
#include<bits/stdc++.h>
using namespace std;
#include "BoardGame_Framework.h"



class MemoryBoard : public bgf::Board<char>{
    public:
    MemoryBoard();

    // to Upate the Game
    bool  update_board(const bgf::Move<char>& move) override;

    // if user is win
    bool is_win(const bgf::Player<char>& player) const override;

    // if user draw in the game
    bool is_draw(const bgf::Player<char>& player) const override;

    // build a matrix
    vector<vector<char>> get_display_matrix() const override;

    // check if the move is valid or not
    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    private:
    static constexpr char BLANK = ' ';
    static constexpr char HIDDEN = '?';
};

// inherit form parent ConsoleUi
class MemoryConsoleUI : public bgf::ConsoleUI<char> {

    public:
    MemoryConsoleUI();

    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;

};

#endif //XO_GAME_MEMORY_GAME_H
