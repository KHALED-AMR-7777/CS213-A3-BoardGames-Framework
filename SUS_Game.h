#pragma once

#include "BoardGame_Framework.h"

#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

using namespace bgf;

class SUSBoard : public Board<char> {
private:
    static constexpr char BLANK = ' ';

    int score_s = 0;
    int score_u = 0;

    int count_sus_through(int x, int y) const;
    bool cell_is(int x, int y, char c) const;
    int score_of(char symbol) const;
    void add_score(char symbol, int points);

public:
    SUSBoard();

    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    bool undo_move(const Move<char>& move) override;
    std::unique_ptr<Board<char>> clone() const override;
    std::vector<Move<char>> get_valid_moves(char symbol) const override;

    int get_score(char symbol) const { return score_of(symbol); }
};

class SUSSmartPlayer : public Player<char> {
private:
    char opponent_symbol() const;
    int minimax(SUSBoard& sim, int depth, bool maximizing) const;

public:
    SUSSmartPlayer(std::string name, char symbol);

    std::optional<Move<char>> choose_move() override;
};

class SUSConsoleUI : public ConsoleUI<char> {
private:
    char prompt_letter(const std::string& label) const;

    std::shared_ptr<Player<char>>
        make_player(const std::string& name, char symbol,
                    PlayerType type) const;

public:
    SUSConsoleUI();

    std::array<std::shared_ptr<Player<char>>, 2>
        setup_players() override;

    std::optional<Move<char>>
        get_human_move(const Player<char>& player) override;
};
