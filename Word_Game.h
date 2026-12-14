
#ifndef WORD_GAME_H
#define WORD_GAME_H

#include "BoardGame_Framework.h"

#include <array>
#include <cctype>
#include <memory>
#include <optional>
#include <string>
#include <unordered_set>
#include <vector>

class Word_Board : public bgf::Board<char> {

private:
    static constexpr char BLANK = ' ';

    std::unordered_set<std::string> dictionary;

    void load_dictionary(const std::string& filename);

    static std::string normalize_word(const std::string& word);

    bool is_valid_word(const std::string& word) const;

    bool has_winning_word() const;

public:
    explicit Word_Board(const std::string& dict_file = "dic.txt");

    bool update_board(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;

    bool is_lose(const bgf::Player<char>& player) const override;

    bool is_draw(const bgf::Player<char>& player) const override;

    bool game_is_over(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    std::optional<bgf::Move<char>> find_winning_move() const;
};


class Word_UI : public bgf::ConsoleUI<char> {

public:
    Word_UI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;

    std::optional<bgf::Move<char>> get_human_move(
        const bgf::Player<char>& player
    ) override;
};

#endif

