#include "FourInARow_Game.h"

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <utility>

using namespace bgf;

FourInARowBoard::FourInARowBoard()
    : Board<char>(ROWS, COLS, BLANK) {
}

int FourInARowBoard::lowest_empty_row(int col) const {
    for (int r = ROWS - 1; r >= 0; --r) {
        if (board[r][col] == BLANK)
            return r;
    }
    return -1;
}

bool FourInARowBoard::update_board(const Move<char>& move) {
    int col = move.get_y();
    char symbol = move.get_symbol();

    if (col < 0 || col >= COLS)
        return false;
    if (symbol != 'X' && symbol != 'O')
        return false;

    int row = lowest_empty_row(col);
    if (row == -1)
        return false;

    board[row][col] = symbol;
    ++n_moves;
    return true;
}

bool FourInARowBoard::undo_move(const Move<char>& move) {
    int col = move.get_y();
    if (col < 0 || col >= COLS)
        return false;

    for (int r = 0; r < ROWS; ++r) {
        if (board[r][col] != BLANK) {
            board[r][col] = BLANK;
            --n_moves;
            return true;
        }
    }
    return false;
}

int FourInARowBoard::count_direction(int x, int y, int dx, int dy,
                                     char symbol) const {
    int count = 0;
    while (in_bounds(x, y) && board[x][y] == symbol) {
        ++count;
        x += dx;
        y += dy;
    }
    return count;
}

bool FourInARowBoard::has_four(char symbol) const {
    const int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };

    for (int x = 0; x < ROWS; ++x) {
        for (int y = 0; y < COLS; ++y) {
            if (board[x][y] != symbol)
                continue;
            for (const auto& d : dirs) {
                if (count_direction(x, y, d[0], d[1], symbol) >= 4)
                    return true;
            }
        }
    }
    return false;
}

bool FourInARowBoard::is_win(const Player<char>& player) const {
    return has_four(player.get_symbol());
}

bool FourInARowBoard::is_draw(const Player<char>& player) const {
    if (n_moves != ROWS * COLS)
        return false;
    return !has_four('X') && !has_four('O');
}

std::unique_ptr<Board<char>> FourInARowBoard::clone() const {
    return std::make_unique<FourInARowBoard>(*this);
}

std::vector<Move<char>>
FourInARowBoard::get_valid_moves(char symbol) const {
    std::vector<Move<char>> moves;
    for (int c = 0; c < COLS; ++c) {
        int r = lowest_empty_row(c);
        if (r != -1)
            moves.emplace_back(r, c, symbol);
    }
    return moves;
}

FourInARowSmartPlayer::FourInARowSmartPlayer(std::string name, char symbol)
    : Player<char>(std::move(name), symbol, PlayerType::AI) {
}

char FourInARowSmartPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int FourInARowSmartPlayer::evaluate(const Board<char>& b) const {
    int score = 0;
    char opp = opponent_symbol();
    int center = b.get_columns() / 2;

    for (int r = 0; r < b.get_rows(); ++r) {
        for (int c = 0; c < b.get_columns(); ++c) {
            char cell = b.get_cell(r, c);
            int weight = 4 - std::abs(c - center);
            if (cell == this->symbol)      score += weight;
            else if (cell == opp)          score -= weight;
        }
    }
    return score;
}

int FourInARowSmartPlayer::minimax(Board<char>& sim, int depth,
                                   int alpha, int beta,
                                   bool maximizing) const {
    Player<char> me("me", this->symbol, PlayerType::AI);
    Player<char> opp("opp", opponent_symbol(), PlayerType::HUMAN);

    if (sim.is_win(me))   return 100000 + depth;
    if (sim.is_win(opp))  return -100000 - depth;
    if (sim.is_draw(me))  return 0;
    if (depth == 0)       return evaluate(sim);

    char current = maximizing ? this->symbol : opponent_symbol();
    auto moves = sim.get_valid_moves(current);
    if (moves.empty())
        return 0;

    if (maximizing) {
        int best = std::numeric_limits<int>::min();
        for (const auto& move : moves) {
            if (!sim.update_board(move)) continue;
            int score = minimax(sim, depth - 1, alpha, beta, false);
            sim.undo_move(move);

            best = std::max(best, score);
            alpha = std::max(alpha, best);
            if (beta <= alpha) break;
        }
        return best;
    }
    else {
        int best = std::numeric_limits<int>::max();
        for (const auto& move : moves) {
            if (!sim.update_board(move)) continue;
            int score = minimax(sim, depth - 1, alpha, beta, true);
            sim.undo_move(move);

            best = std::min(best, score);
            beta = std::min(beta, best);
            if (beta <= alpha) break;
        }
        return best;
    }
}

std::optional<Move<char>> FourInARowSmartPlayer::choose_move() {
    const Board<char>* board = this->get_board_ptr();
    if (!board)
        return std::nullopt;

    std::unique_ptr<Board<char>> sim = board->clone();
    if (!sim)
        return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<Move<char>> best_move = std::nullopt;

    for (const auto& move : sim->get_valid_moves(this->symbol)) {
        if (!sim->update_board(move))
            continue;

        int score = minimax(*sim, MAX_DEPTH - 1,
                            std::numeric_limits<int>::min(),
                            std::numeric_limits<int>::max(), false);
        sim->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}

FourInARowConsoleUI::FourInARowConsoleUI()
    : ConsoleUI<char>(1) {
}

std::array<std::shared_ptr<Player<char>>, 2>
FourInARowConsoleUI::setup_players() {
    std::array<std::shared_ptr<Player<char>>, 2> players;

    for (int i = 0; i < 2; ++i) {
        char symbol = (i == 0) ? 'X' : 'O';
        std::string label = (i == 0) ? "Player X" : "Player O";

        std::string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);

        if (type == PlayerType::RANDOM)
            players[i] = std::make_shared<RandomPlayer<char>>(name, symbol);
        else if (type == PlayerType::AI)
            players[i] = std::make_shared<FourInARowSmartPlayer>(name, symbol);
        else
            players[i] = std::make_shared<Player<char>>(
                name, symbol, PlayerType::HUMAN);
    }
    return players;
}

std::optional<Move<char>>
FourInARowConsoleUI::get_human_move(const Player<char>& player) {
    int col;
    std::cout << "\n" << player.get_name()
              << " (" << player.get_symbol() << ")"
              << ", enter column (0 to 6): ";

    while (!(std::cin >> col) || col < 0 || col > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter a number between 0 and 6: ";
    }
    return Move<char>(0, col, player.get_symbol());
}

void FourInARowConsoleUI::display_board_matrix(
    const std::vector<std::vector<char>>& matrix) const {
    int rows = matrix.size();
    int cols = matrix[0].size();

    std::cout << "\n    ";
    for (int j = 0; j < cols; ++j)
        std::cout << " " << j << "  ";
    std::cout << "\n";

    for (int i = 0; i < rows; ++i) {
        std::cout << "   " << std::string(cols * 4 + 1, '-') << "\n";
        std::cout << " " << i << " |";
        for (int j = 0; j < cols; ++j)
            std::cout << " " << matrix[i][j] << " |";
        std::cout << "\n";
    }
    std::cout << "   " << std::string(cols * 4 + 1, '-') << "\n\n";
}