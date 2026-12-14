#include "Diamond_Game.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <cstdlib>
#include <limits>

using namespace std;


DiamondBoard::DiamondBoard()
    : bgf::Board<char>(5, 5, ' ') {
}

bool DiamondBoard::is_valid_cell(int x, int y) const {
    if (!in_bounds(x, y))
        return false;

    return abs(x - 2) + abs(y - 2) <= 2;
}

bool DiamondBoard::has_line(
    char symbol,
    int length,
    int& startX,
    int& startY,
    int& directionX,
    int& directionY
) const {

    const int directions[4][2] = {
        {0, 1},   
        {1, 0},   
        {1, 1},   
        {1, -1}   
    };

    for (int x = 0; x < rows; x++) {
        for (int y = 0; y < columns; y++) {

            for (const auto& direction : directions) {

                int dx = direction[0];
                int dy = direction[1];

                bool found = true;

                for (int i = 0; i < length; i++) {

                    int nx = x + i * dx;
                    int ny = y + i * dy;

                    if (!is_valid_cell(nx, ny) ||
                        board[nx][ny] != symbol) {

                        found = false;
                        break;
                    }
                }

                if (found) {
                    startX = x;
                    startY = y;
                    directionX = dx;
                    directionY = dy;
                    return true;
                }
            }
        }
    }

    return false;
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!is_valid_cell(x, y))
        return false;

    if (symbol != 'X' && symbol != 'O')
        return false;

    if (move.has_origin())
        return false;

    if (board[x][y] != ' ')
        return false;

    board[x][y] = symbol;
    n_moves++;

    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();

    if (!is_valid_cell(x, y))
        return false;

    if (board[x][y] != move.get_symbol())
        return false;

    board[x][y] = ' ';
    n_moves--;

    return true;
}

bool DiamondBoard::is_win(
    const bgf::Player<char>& player
) const {

    return has_winning_pattern(player.get_symbol());
}

bool DiamondBoard::is_full() const {

    for (int x = 0; x < rows; x++) {
        for (int y = 0; y < columns; y++) {

            if (is_valid_cell(x, y) && board[x][y] == ' ')
                return false;
        }
    }

    return true;
}

bool DiamondBoard::is_draw(
    const bgf::Player<char>& player
) const {

    return is_full();
}

unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {

    return make_unique<DiamondBoard>(*this);
}

vector<bgf::Move<char>>
DiamondBoard::get_valid_moves(char symbol) const {

    vector<bgf::Move<char>> moves;

    for (int x = 0; x < rows; x++) {
        for (int y = 0; y < columns; y++) {

            if (is_valid_cell(x, y) && board[x][y] == ' ') {
                moves.emplace_back(x, y, symbol);
            }
        }
    }

    return moves;
}

bool DiamondBoard::has_winning_pattern(char symbol) const {

    struct WinningLine {
        int direction;
        vector<pair<int, int>> cells;
    };

    vector<WinningLine> linesOfThree;
    vector<WinningLine> linesOfFour;

    const int directions[4][2] = {
        {0, 1},
        {1, 0},
        {1, 1},
        {1, -1}
    };

    auto findLines = [&](int length,
        vector<WinningLine>& result) {

            for (int x = 0; x < rows; x++) {
                for (int y = 0; y < columns; y++) {

                    for (int d = 0; d < 4; d++) {

                        int dx = directions[d][0];
                        int dy = directions[d][1];

                        WinningLine line;
                        line.direction = d;

                        bool valid = true;

                        for (int i = 0; i < length; i++) {

                            int nx = x + i * dx;
                            int ny = y + i * dy;

                            if (!is_valid_cell(nx, ny) ||
                                board[nx][ny] != symbol) {

                                valid = false;
                                break;
                            }

                            line.cells.emplace_back(nx, ny);
                        }

                        if (valid)
                            result.push_back(line);
                    }
                }
            }
        };

    findLines(3, linesOfThree);
    findLines(4, linesOfFour);

    
    for (const auto& line3 : linesOfThree) {
        for (const auto& line4 : linesOfFour) {

            if (line3.direction == line4.direction)
                continue;

            int commonCells = 0;

            for (const auto& cell3 : line3.cells) {
                for (const auto& cell4 : line4.cells) {

                    if (cell3 == cell4)
                        commonCells++;
                }
            }

            if (commonCells == 1)
                return true;
        }
    }

    return false;
}



DiamondSmartPlayer::DiamondSmartPlayer(
    string name,
    char symbol
)
    : bgf::Player<char>(
        name,
        symbol,
        bgf::PlayerType::AI
    ) {
}


int DiamondSmartPlayer::evaluate_board(
    const DiamondBoard& currentBoard,
    char aiSymbol,
    char opponentSymbol
) {

    const int directions[4][2] = {
        {0, 1},
        {1, 0},
        {1, 1},
        {1, -1}
    };

    int score = 0;

    for (int length = 3; length <= 4; length++) {

        for (int x = 0; x < 5; x++) {
            for (int y = 0; y < 5; y++) {

                for (int d = 0; d < 4; d++) {

                    int aiCount = 0;
                    int opponentCount = 0;
                    bool valid = true;

                    int dx = directions[d][0];
                    int dy = directions[d][1];

                    for (int i = 0; i < length; i++) {

                        int nx = x + i * dx;
                        int ny = y + i * dy;

                        if (nx < 0 || nx >= 5 ||
                            ny < 0 || ny >= 5) {

                            valid = false;
                            break;
                        }

                        char cell = currentBoard.get_cell(nx, ny);

                        if (cell != ' ' &&
                            !(abs(nx - 2) + abs(ny - 2) <= 2)) {

                            valid = false;
                            break;
                        }

                        if (cell == aiSymbol)
                            aiCount++;

                        else if (cell == opponentSymbol)
                            opponentCount++;
                    }

                    if (!valid)
                        continue;


                    if (aiCount > 0 && opponentCount > 0)
                        continue;

                    const int weights[5] = {
                        0, 2, 10, 50, 200
                    };

                    if (opponentCount == 0)
                        score += weights[aiCount];

                    if (aiCount == 0)
                        score -= weights[opponentCount];
                }
            }
        }
    }

    return score;
}

int DiamondSmartPlayer::minimax(
    DiamondBoard& currentBoard,
    char aiSymbol,
    char opponentSymbol,
    int depth,
    int alpha,
    int beta,
    bool maximizing
) {

    if (currentBoard.has_winning_pattern(aiSymbol))
        return 100000 + depth;

    if (currentBoard.has_winning_pattern(opponentSymbol))
        return -100000 - depth;

    if (currentBoard.is_full())
        return 0;

    if (depth == 0)
        return evaluate_board(
            currentBoard,
            aiSymbol,
            opponentSymbol
        );

    char currentSymbol =
        maximizing ? aiSymbol : opponentSymbol;

    vector<bgf::Move<char>> moves =
        currentBoard.get_valid_moves(currentSymbol);

    if (maximizing) {

        int bestScore = numeric_limits<int>::min();

        for (const auto& move : moves) {

            currentBoard.update_board(move);

            int score = minimax(
                currentBoard,
                aiSymbol,
                opponentSymbol,
                depth - 1,
                alpha,
                beta,
                false
            );

            currentBoard.undo_move(move);

            bestScore = max(bestScore, score);
            alpha = max(alpha, bestScore);

            if (beta <= alpha)
                break;
        }

        return bestScore;
    }
    else {

        int bestScore = numeric_limits<int>::max();

        for (const auto& move : moves) {

            currentBoard.update_board(move);

            int score = minimax(
                currentBoard,
                aiSymbol,
                opponentSymbol,
                depth - 1,
                alpha,
                beta,
                true
            );

            currentBoard.undo_move(move);

            bestScore = min(bestScore, score);
            beta = min(beta, bestScore);

            if (beta <= alpha)
                break;
        }

        return bestScore;
    }
}

optional<bgf::Move<char>>
DiamondSmartPlayer::choose_move() {

    if (!this->boardPtr)
        return nullopt;

    const DiamondBoard* originalBoard =
        dynamic_cast<const DiamondBoard*>(this->boardPtr);

    if (!originalBoard)
        return nullopt;

    unique_ptr<bgf::Board<char>> copiedBoard =
        originalBoard->clone();

    DiamondBoard* simulationBoard =
        dynamic_cast<DiamondBoard*>(copiedBoard.get());

    if (!simulationBoard)
        return nullopt;

    char aiSymbol = this->symbol;
    char opponentSymbol =
        (aiSymbol == 'X') ? 'O' : 'X';

    vector<bgf::Move<char>> moves =
        simulationBoard->get_valid_moves(aiSymbol);

    if (moves.empty())
        return nullopt;

    int bestScore = numeric_limits<int>::min();

    optional<bgf::Move<char>> bestMove = nullopt;

 
    const int searchDepth = 3;

    for (const auto& move : moves) {

        simulationBoard->update_board(move);

        int score = minimax(
            *simulationBoard,
            aiSymbol,
            opponentSymbol,
            searchDepth - 1,
            numeric_limits<int>::min(),
            numeric_limits<int>::max(),
            false
        );

        simulationBoard->undo_move(move);

        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }
    }

    return bestMove;
}

DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}


std::array<std::shared_ptr<bgf::Player<char>>, 2>
DiamondConsoleUI::setup_players() {

    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    for (int i = 0; i < 2; i++) {

        std::string name = prompt_player_name(
            i == 0 ? "Player X" : "Player O"
        );

        bgf::PlayerType type = prompt_player_type(name);

        char symbol = (i == 0) ? 'X' : 'O';

        if (type == bgf::PlayerType::HUMAN) {

            players[i] = std::make_shared<bgf::Player<char>>(
                name, symbol, type
            );
        }
        else if (type == bgf::PlayerType::RANDOM) {

            players[i] = std::make_shared<bgf::RandomPlayer<char>>(
                name, symbol
            );
        }
        else {

            players[i] = std::make_shared<DiamondSmartPlayer>(
                name, symbol
            );
        }
    }

    return players;
}

optional<bgf::Move<char>>
DiamondConsoleUI::get_human_move(
    const bgf::Player<char>& player
) {

    int row, column;

    cout << player.get_name()
        << " (" << player.get_symbol() << "), enter row and column (0-4): ";

    if (!(cin >> row >> column)) {

        cin.clear();
        cin.ignore(
            numeric_limits<streamsize>::max(),
            '\n'
        );

        return nullopt;
    }

    return bgf::Move<char>(
        row,
        column,
        player.get_symbol()
    );
}
void DiamondConsoleUI::display_board_matrix(
    const vector<vector<char>>& matrix
) const {

    cout << "\n       DIAMOND TIC-TAC-TOE\n\n";

    cout << "       0   1   2   3   4\n";

    for (int x = 0; x < 5; x++) {

        cout << "   " << x << "  ";

        for (int y = 0; y < 5; y++) {

            if (abs(x - 2) + abs(y - 2) <= 2) {

                char cell = matrix[x][y];

                if (cell == ' ')
                    cout << " .  ";
                else
                    cout << " " << cell << "  ";
            }
            else {
                cout << "    ";
            }
        }

        cout << "\n\n";
    }

    cout << endl;
}
