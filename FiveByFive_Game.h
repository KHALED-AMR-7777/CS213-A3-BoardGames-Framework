#ifndef FIVEBYFIVE_GAME_H
#define FIVEBYFIVE_GAME_H

#include "BoardGame_Framework.h"
#include <string>
#include <vector>
#include <array>
#include <memory>
#include <optional>

class FiveByFive_Board : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

    int count_three_in_a_row(char sym) const;

public:
    FiveByFive_Board();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class FiveByFive_SmartPlayer : public bgf::Player<char> {
public:
    FiveByFive_SmartPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

class FiveByFive_UI : public bgf::ConsoleUI<char> {
public:
    FiveByFive_UI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;

    std::optional<bgf::Move<char>> get_human_move(
        const bgf::Player<char>& player) override;
};

#endif
