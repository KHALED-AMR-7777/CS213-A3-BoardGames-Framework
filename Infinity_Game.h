#pragma once

#include "BoardGame_Framework.h"

#include <array>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

using namespace bgf;

class InfinityBoard : public Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr int MAX_MARKS = 6;

    std::vector<std::pair<int, int>> history;
    std::vector<bool> erased_flags;
    std::vector<std::pair<int, int>> erased_cells;
    std::vector<char> erased_symbols;

    bool has_line(char symbol) const;

public:
    InfinityBoard();

    bool update_board(const Move<char>& move) override;
    bool undo_move(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    std::unique_ptr<Board<char>> clone() const override;
    std::vector<Move<char>> get_valid_moves(char symbol) const override;
};

class InfinityConsoleUI : public ConsoleUI<char> {
public:
    InfinityConsoleUI();

    std::array<std::shared_ptr<Player<char>>, 2>
        setup_players() override;

    std::optional<Move<char>>
        get_human_move(const Player<char>& player) override;
};
