#include "SUS_Game.h"

#include <algorithm>
#include <iostream>
#include <limits>
#include <utility>

using namespace bgf;

SUSBoard::SUSBoard()
    : Board<char>(3, 3, BLANK) {
}

bool SUSBoard::cell_is(int x, int y, char c) const {
    return in_bounds(x, y) && board[x][y] == c;
}

int SUSBoard::score_of(char symbol) const {
    return (symbol == 'S') ? score_s : score_u;
}

void SUSBoard::add_score(char symbol, int points) {
    if (symbol == 'S') score_s += points;
    else               score_u += points;
}

int SUSBoard::count_sus_through(int x, int y) const {
    const int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };
    char c = board[x][y];
    int count = 0;

    for (const auto& d : dirs) {
        int dx = d[0];
        int dy = d[1];

        if (c == 'U') {
            if (cell_is(x - dx, y - dy, 'S') && cell_is(x + dx, y + dy, 'S'))
                ++count;
        }
        else if (c == 'S') {
            if (cell_is(x + dx, y + dy, 'U') && cell_is(x + 2 * dx, y + 2 * dy, 'S'))
                ++count;
            if (cell_is(x - dx, y - dy, 'U') && cell_is(x - 2 * dx, y - 2 * dy, 'S'))
                ++count;
        }
    }
    return count;
}

bool SUSBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK)
        return false;
    if (symbol != 'S' && symbol != 'U')
        return false;

    board[x][y] = symbol;
    ++n_moves;

    add_score(symbol, count_sus_through(x, y));
    return true;
}

bool SUSBoard::undo_move(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != move.get_symbol())
        return false;

    add_score(board[x][y], -count_sus_through(x, y));
    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool SUSBoard::is_win(const Player<char>& player) const {
    if (n_moves != 9)
        return false;

    char me = player.get_symbol();
    char other = (me == 'S') ? 'U' : 'S';
    return score_of(me) > score_of(other);
}

bool SUSBoard::is_draw(const Player<char>& player) const {
    return n_moves == 9 && score_s == score_u;
}

std::unique_ptr<Board<char>> SUSBoard::clone() const {
    return std::make_unique<SUSBoard>(*this);
}

std::vector<Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<Move<char>> moves;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK)
                moves.emplace_back(i, j, symbol);
        }
    }
    return moves;
}

SUSSmartPlayer::SUSSmartPlayer(std::string name, char symbol)
    : Player<char>(std::move(name), symbol, PlayerType::AI) {
}

char SUSSmartPlayer::opponent_symbol() const {
    return (this->symbol == 'S') ? 'U' : 'S';
}

int SUSSmartPlayer::minimax(SUSBoard& sim, int depth, bool maximizing) const {
    if (sim.get_n_moves() == 9)
        return sim.get_score(this->symbol) - sim.get_score(opponent_symbol());

    char current = maximizing ? this->symbol : opponent_symbol();
    int best = maximizing ? std::numeric_limits<int>::min()
                          : std::numeric_limits<int>::max();

    for (const auto& move : sim.get_valid_moves(current)) {
        if (!sim.update_board(move))
            continue;

        int score = minimax(sim, depth + 1, !maximizing);
        sim.undo_move(move);

        if (maximizing) best = std::max(best, score);
        else            best = std::min(best, score);
    }
    return best;
}

std::optional<Move<char>> SUSSmartPlayer::choose_move() {
    const SUSBoard* original = dynamic_cast<const SUSBoard*>(this->boardPtr);
    if (!original)
        return std::nullopt;

    SUSBoard sim(*original);

    int best_score = std::numeric_limits<int>::min();
    std::optional<Move<char>> best_move = std::nullopt;

    for (const auto& move : sim.get_valid_moves(this->symbol)) {
        if (!sim.update_board(move))
            continue;

        int score = minimax(sim, 1, false);
        sim.undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}

SUSConsoleUI::SUSConsoleUI()
    : ConsoleUI<char>(3) {
}

char SUSConsoleUI::prompt_letter(const std::string& label) const {
    char letter;
    std::cout << label << ", choose your letter (S or U): ";
    while (!(std::cin >> letter) ||
           (letter != 'S' && letter != 's' && letter != 'U' && letter != 'u')) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid. Enter S or U: ";
    }
    return (letter == 's') ? 'S' : (letter == 'u') ? 'U' : letter;
}

std::shared_ptr<Player<char>>
SUSConsoleUI::make_player(const std::string& name, char symbol,
                          PlayerType type) const {
    if (type == PlayerType::RANDOM)
        return std::make_shared<RandomPlayer<char>>(name, symbol);
    if (type == PlayerType::AI)
        return std::make_shared<SUSSmartPlayer>(name, symbol);
    return std::make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
}

std::array<std::shared_ptr<Player<char>>, 2>
SUSConsoleUI::setup_players() {
    std::string name1 = prompt_player_name("Player 1");
    PlayerType type1 = prompt_player_type("Player 1");
    char letter1 = prompt_letter(name1);
    char letter2 = (letter1 == 'S') ? 'U' : 'S';

    std::cout << name1 << " plays '" << letter1 << "'.\n";

    std::string name2 = prompt_player_name("Player 2");
    PlayerType type2 = prompt_player_type("Player 2");

    std::cout << name2 << " plays '" << letter2 << "'.\n";

    return {
        make_player(name1, letter1, type1),
        make_player(name2, letter2, type2)
    };
}

std::optional<Move<char>>
SUSConsoleUI::get_human_move(const Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name()
              << " (" << player.get_symbol() << ")"
              << ", enter row and column (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter two numbers between 0 and 2: ";
    }
    return Move<char>(x, y, player.get_symbol());
}
