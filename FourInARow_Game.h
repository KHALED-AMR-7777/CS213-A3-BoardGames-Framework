#pragma once

#include "BoardGame_Framework.h"

#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

using namespace bgf;

class FourInARowBoard : public Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr int ROWS = 6;
    static constexpr int COLS = 7;

    int lowest_empty_row(int col) const;
    bool has_four(char symbol) const;
    int count_direction(int x, int y, int dx, int dy, char symbol) const;

public:
    FourInARowBoard();

    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    bool undo_move(const Move<char>& move) override;
    std::unique_ptr<Board<char>> clone() const override;
    std::vector<Move<char>> get_valid_moves(char symbol) const override;
};

class FourInARowSmartPlayer : public Player<char> {
private:
    static constexpr int MAX_DEPTH = 5;

    char opponent_symbol() const;
    int evaluate(const Board<char>& b) const;

    int minimax(Board<char>& sim, int depth, int alpha, int beta,
                bool maximizing) const;

public:
    FourInARowSmartPlayer(std::string name, char symbol);

    std::optional<Move<char>> choose_move() override;
};

class FourInARowConsoleUI : public ConsoleUI<char> {
public:
    FourInARowConsoleUI();

    std::array<std::shared_ptr<Player<char>>, 2>
        setup_players() override;

    std::optional<Move<char>>
        get_human_move(const Player<char>& player) override;
        void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
};
