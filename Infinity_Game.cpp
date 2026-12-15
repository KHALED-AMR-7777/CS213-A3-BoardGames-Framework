#include "Infinity_Game.h"

#include <iostream>
#include <limits>

using namespace bgf;

InfinityBoard::InfinityBoard()
    : Board<char>(3, 3, BLANK) {
}

bool InfinityBoard::has_line(char s) const {
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s)
            return true;
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s)
            return true;
    }
    if (board[0][0] == s && board[1][1] == s && board[2][2] == s)
        return true;
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s)
        return true;
    return false;
}

bool InfinityBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK)
        return false;

    board[x][y] = symbol;
    history.push_back({ x, y });
    ++n_moves;

    if (history.size() > MAX_MARKS) {
        int old_x = history[0].first;
        int old_y = history[0].second;

        erased_flags.push_back(true);
        erased_cells.push_back({ old_x, old_y });
        erased_symbols.push_back(board[old_x][old_y]);

        board[old_x][old_y] = BLANK;
        history.erase(history.begin());
    }
    else {
        erased_flags.push_back(false);
        erased_cells.push_back({ -1, -1 });
        erased_symbols.push_back(BLANK);
    }
    return true;
}

bool InfinityBoard::undo_move(const Move<char>& move) {
    if (history.empty() || erased_flags.empty())
        return false;

    bool was_erased = erased_flags.back();
    std::pair<int, int> cell = erased_cells.back();
    char symbol = erased_symbols.back();

    erased_flags.pop_back();
    erased_cells.pop_back();
    erased_symbols.pop_back();

    std::pair<int, int> last = history.back();
    board[last.first][last.second] = BLANK;
    history.pop_back();

    if (was_erased) {
        board[cell.first][cell.second] = symbol;
        history.insert(history.begin(), cell);
    }

    --n_moves;
    return true;
}

bool InfinityBoard::is_win(const Player<char>& player) const {
    return has_line(player.get_symbol());
}

bool InfinityBoard::is_draw(const Player<char>& player) const {
    return false;
}

std::unique_ptr<Board<char>> InfinityBoard::clone() const {
    return std::make_unique<InfinityBoard>(*this);
}

std::vector<Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    std::vector<Move<char>> moves;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK)
                moves.emplace_back(i, j, symbol);
        }
    }
    return moves;
}

InfinityConsoleUI::InfinityConsoleUI()
    : ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<Player<char>>, 2>
InfinityConsoleUI::setup_players() {
    std::array<std::shared_ptr<Player<char>>, 2> players;

    for (int i = 0; i < 2; ++i) {
        char symbol = (i == 0) ? 'X' : 'O';
        std::string label = (i == 0) ? "Player X" : "Player O";

        std::string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);

        if (type == PlayerType::RANDOM || type == PlayerType::AI)
            players[i] = std::make_shared<RandomPlayer<char>>(name, symbol);
        else
            players[i] = std::make_shared<Player<char>>(
                name, symbol, PlayerType::HUMAN);
    }
    return players;
}

std::optional<Move<char>>
InfinityConsoleUI::get_human_move(const Player<char>& player) {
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
