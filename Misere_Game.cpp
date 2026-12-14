#include "Misere_Game.h"

#include <algorithm>
#include <iostream>
#include <limits>
#include <utility>


MisereBoard::MisereBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}


bool MisereBoard::update_board(const bgf::Move<char>& move)
{

    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) 
    {
        return false;
    }

    if (symbol != 'X' && symbol != 'O') 
    {
        return false;
    }

    board[x][y] = symbol;

    ++n_moves;

    return true;
}

bool MisereBoard::is_win(const bgf::Player<char>& player) const 
{
    return false;
}


bool MisereBoard::is_lose(const bgf::Player<char>& player) const
{

    char symbol = player.get_symbol();


    for (int i = 0; i < 3; ++i) 
    {

        if (board[i][0] == symbol &&
            board[i][1] == symbol &&
            board[i][2] == symbol) 
        {
            return true;
        }

        if (board[0][i] == symbol &&
            board[1][i] == symbol &&
            board[2][i] == symbol) 
        {
            return true;
        }
    }


    if (board[0][0] == symbol &&
        board[1][1] == symbol &&
        board[2][2] == symbol) 
    {
        return true;
    }


    if (board[0][2] == symbol &&
        board[1][1] == symbol &&
        board[2][0] == symbol)
    {
        return true;
    }

    return false;
}



bool MisereBoard::is_draw(const bgf::Player<char>& player) const 
{

    if (n_moves != 9) 
    {
        return false;
    }

    bgf::Player<char> opponent(
        "Opponent",
        player.get_symbol() == 'X' ? 'O' : 'X',
        bgf::PlayerType::HUMAN
    );

    return !is_lose(player) && !is_lose(opponent);
}



bool MisereBoard::undo_move(const bgf::Move<char>& move) 
{

    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) 
    {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;

    return true;
}



std::unique_ptr<bgf::Board<char>> MisereBoard::clone() const 
{
    return std::make_unique<MisereBoard>(*this);
}



std::vector<bgf::Move<char>>
MisereBoard::get_valid_moves(char symbol) const 
{

    std::vector<bgf::Move<char>> moves;

    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j) 
        {
            if (board[i][j] == BLANK) 
            {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}



MisereSmartPlayer::MisereSmartPlayer
(
    std::string name,
    char symbol
)
    : bgf::Player<char>
    (
        std::move(name),
        symbol,
        bgf::PlayerType::AI
    ) {
}


char MisereSmartPlayer::opponent_symbol() const 
{
    return (this->symbol == 'X') ? 'O' : 'X';
}


int MisereSmartPlayer::minimax
(
    bgf::Board<char>& sim_board,
    int depth,
    bool is_maximizing
) const 
{

    bgf::Player<char> self_probe
    (
        this->name,
        this->symbol,
        bgf::PlayerType::AI
    );

    bgf::Player<char> opp_probe
    (        "Opponent",
        opponent_symbol(),
        bgf::PlayerType::HUMAN
    );

    if (sim_board.is_lose(self_probe)) 
    {
        return -10 + depth;
    }

    if (sim_board.is_lose(opp_probe)) 
    {
        return 10 - depth;
    }

    if (sim_board.is_draw(self_probe)) 
    {
        return 0;
    }


    if (is_maximizing) 
    {

        int best_score = std::numeric_limits<int>::min();

        for (const auto& move :
            sim_board.get_valid_moves(this->symbol)) 
        {

            if (!sim_board.update_board(move)) 
            {
                continue;
            }

            int score = minimax
            (
                sim_board,
                depth + 1,
                false
            );

            sim_board.undo_move(move);

            best_score = std::max(best_score, score);
        }

        return best_score;
    }


    else {

        int best_score = std::numeric_limits<int>::max();

        for (const auto& move :
            sim_board.get_valid_moves(opponent_symbol())) 
        {

            if (!sim_board.update_board(move)) 
            {
                continue;
            }

            int score = minimax
            (
                sim_board,
                depth + 1,
                true
            );

            sim_board.undo_move(move);

            best_score = std::min(best_score, score);
        }

        return best_score;
    }
}


std::optional<bgf::Move<char>>
MisereSmartPlayer::choose_move() 
{
    const bgf::Board<char>* board = this->get_board_ptr();

    if (!board) 
    {
        return std::nullopt;
    }

    std::unique_ptr<bgf::Board<char>> sim_board =
        board->clone();

    if (!sim_board) 
    {
        return std::nullopt;
    }

    std::vector<bgf::Move<char>> candidates =
        sim_board->get_valid_moves(this->symbol);

    if (candidates.empty()) 
    {
        return std::nullopt;
    }

    int best_score = std::numeric_limits<int>::min();

    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) 
    {

        if (!sim_board->update_board(move)) 
        {
            continue;
        }

        int score = minimax
        (
            *sim_board,
            0,
            false
        );

        sim_board->undo_move(move);

        if (score > best_score) 
        {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}



MisereConsoleUI::MisereConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}


std::array<std::shared_ptr<bgf::Player<char>>, 2>
MisereConsoleUI::setup_players() {

    auto create_player =
        [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {

        std::string name = prompt_player_name(label);

        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {

        case bgf::PlayerType::RANDOM:

            return std::make_shared<bgf::RandomPlayer<char>>
            (
                name,
                symbol
            );

        case bgf::PlayerType::AI:

            return std::make_shared<MisereSmartPlayer>
            (
                name,
                symbol
            );

        case bgf::PlayerType::HUMAN:

        default:

            return std::make_shared<bgf::Player<char>>
            (
                name,
                symbol,
                bgf::PlayerType::HUMAN
            );
        }
        };

    return 
    {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}


std::optional<bgf::Move<char>>
MisereConsoleUI::get_human_move
(
    const bgf::Player<char>& player
) 
{

    int x, y;

    std::cout << "\n"
        << player.get_name()
        << " (" << player.get_symbol() << ")"
        << ", enter row and column (0 to 2): ";

    while 
        (
        !(std::cin >> x >> y) ||
        x < 0 || x > 2 ||
        y < 0 || y > 2
        ) {

        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );

        std::cout
            << "Invalid input. Enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(
        x,
        y,
        player.get_symbol()
    );
}

