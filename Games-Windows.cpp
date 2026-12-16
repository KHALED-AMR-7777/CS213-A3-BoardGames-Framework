#define NOMINMAX

#include <windows.h>
#include <array>
#include <memory>
#include <string>

#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "SUS_Game.h"
#include "FourInARow_Game.h"
#include "Infinity_Game.h"

using namespace bgf;

enum GameKind { GAME_XO = 1, GAME_SUS, GAME_FOUR, GAME_INFINITY };

const int ID_GAME_BASE = 10;
const int ID_MODE_AI = 20;
const int ID_MODE_HUMAN = 21;
const int ID_MODE_RANDOM = 22;
const int ID_LETTER_S = 23;
const int ID_LETTER_U = 24;
const int ID_CELL_BASE = 100;

const int MAX_ROWS = 6;
const int MAX_COLS = 7;

HWND g_cells[MAX_ROWS][MAX_COLS];
HWND g_status;
HWND g_buttonS;
HWND g_buttonU;
HFONT g_font;

std::unique_ptr<GameEngine<char>> g_game;
int g_kind = GAME_XO;
int g_rows = 3;
int g_cols = 3;
char g_letter1 = 'S';

std::shared_ptr<Player<char>> make_second_player(int kind, int mode,
                                                 const std::string& name, char symbol) {
    if (mode == ID_MODE_HUMAN)
        return std::make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
    if (mode == ID_MODE_RANDOM)
        return std::make_shared<RandomPlayer<char>>(name, symbol);
    if (kind == GAME_XO)
        return std::make_shared<XOMinimaxPlayer>(name, symbol);
    if (kind == GAME_SUS)
        return std::make_shared<SUSSmartPlayer>(name, symbol);
    if (kind == GAME_FOUR)
        return std::make_shared<FourInARowSmartPlayer>(name, symbol);
    return std::make_shared<RandomPlayer<char>>(name, symbol);
}

void layout_cells() {
    for (int r = 0; r < MAX_ROWS; ++r) {
        for (int c = 0; c < MAX_COLS; ++c) {
            bool visible = (r < g_rows && c < g_cols);
            ShowWindow(g_cells[r][c], visible ? SW_SHOW : SW_HIDE);
            if (visible) {
                int size = (g_rows == 3) ? 100 : 60;
                int gap = (g_rows == 3) ? 105 : 65;
                MoveWindow(g_cells[r][c], 20 + c * gap, 175 + r * gap, size, size, TRUE);
            }
        }
    }
    ShowWindow(g_buttonS, g_kind == GAME_SUS ? SW_SHOW : SW_HIDE);
    ShowWindow(g_buttonU, g_kind == GAME_SUS ? SW_SHOW : SW_HIDE);
}

void update_screen(HWND hwnd) {
    std::vector<std::vector<char>> board = g_game->get_board().get_display_matrix();
    bool over = (g_game->get_status() != GameStatus::IN_PROGRESS);

    for (int r = 0; r < g_rows; ++r) {
        for (int c = 0; c < g_cols; ++c) {
            char label[2] = { board[r][c], '\0' };
            SetWindowTextA(g_cells[r][c], label);
            EnableWindow(g_cells[r][c], !over);
        }
    }

    if (over) {
        std::string msg = g_game->get_status_message();
        SetWindowTextA(g_status, msg.c_str());
        MessageBoxA(hwnd, msg.c_str(), "Game Over", MB_OK);
    }
    else {
        std::string turn = "Turn: " + g_game->get_current_player().get_name();
        SetWindowTextA(g_status, turn.c_str());
    }
}

void start_game(HWND hwnd, int mode) {
    if (g_kind == GAME_FOUR) {
        g_rows = 6;
        g_cols = 7;
    }
    else {
        g_rows = 3;
        g_cols = 3;
    }

    std::shared_ptr<Board<char>> board;
    std::shared_ptr<Player<char>> p1;
    std::shared_ptr<Player<char>> p2;

    if (g_kind == GAME_XO) {
        board = std::make_shared<XOBoard>();
        p1 = std::make_shared<Player<char>>("Player X", 'X', PlayerType::HUMAN);
        p2 = make_second_player(g_kind, mode, "Player O", 'O');
    }
    else if (g_kind == GAME_SUS) {
        char letter2 = (g_letter1 == 'S') ? 'U' : 'S';
        board = std::make_shared<SUSBoard>();
        p1 = std::make_shared<Player<char>>(std::string("Player ") + g_letter1, g_letter1, PlayerType::HUMAN);
        p2 = make_second_player(g_kind, mode, std::string("Player ") + letter2, letter2);
    }
    else if (g_kind == GAME_FOUR) {
        board = std::make_shared<FourInARowBoard>();
        p1 = std::make_shared<Player<char>>("Player X", 'X', PlayerType::HUMAN);
        p2 = make_second_player(g_kind, mode, "Player O", 'O');
    }
    else {
        board = std::make_shared<InfinityBoard>();
        p1 = std::make_shared<Player<char>>("Player X", 'X', PlayerType::HUMAN);
        p2 = make_second_player(g_kind, mode, "Player O", 'O');
    }

    g_game = std::make_unique<GameEngine<char>>(board, std::array<std::shared_ptr<Player<char>>, 2>{ p1, p2 }, nullptr);

    layout_cells();
    update_screen(hwnd);
}

int g_last_mode = ID_MODE_AI;

void handle_cell_click(HWND hwnd, int row, int col) {
    char symbol = g_game->get_current_player().get_symbol();
    int move_row = row;
    if (g_kind == GAME_FOUR)
        move_row = 0;

    if (g_game->submit_move(Move<char>(move_row, col, symbol))) {
        g_game->step_ai();
        update_screen(hwnd);
    }
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_CREATE) {
        CreateWindowA("BUTTON", "X-O", WS_VISIBLE | WS_CHILD,
            20, 10, 80, 30, hwnd, (HMENU)(INT_PTR)(ID_GAME_BASE + GAME_XO), nullptr, nullptr);
        CreateWindowA("BUTTON", "SUS", WS_VISIBLE | WS_CHILD,
            105, 10, 80, 30, hwnd, (HMENU)(INT_PTR)(ID_GAME_BASE + GAME_SUS), nullptr, nullptr);
        CreateWindowA("BUTTON", "4-in-a-row", WS_VISIBLE | WS_CHILD,
            190, 10, 90, 30, hwnd, (HMENU)(INT_PTR)(ID_GAME_BASE + GAME_FOUR), nullptr, nullptr);
        CreateWindowA("BUTTON", "Infinity", WS_VISIBLE | WS_CHILD,
            285, 10, 80, 30, hwnd, (HMENU)(INT_PTR)(ID_GAME_BASE + GAME_INFINITY), nullptr, nullptr);

        CreateWindowA("BUTTON", "vs Smart AI", WS_VISIBLE | WS_CHILD,
            20, 50, 105, 30, hwnd, (HMENU)(INT_PTR)ID_MODE_AI, nullptr, nullptr);
        CreateWindowA("BUTTON", "vs Random", WS_VISIBLE | WS_CHILD,
            130, 50, 105, 30, hwnd, (HMENU)(INT_PTR)ID_MODE_RANDOM, nullptr, nullptr);
        CreateWindowA("BUTTON", "2 Players", WS_VISIBLE | WS_CHILD,
            240, 50, 105, 30, hwnd, (HMENU)(INT_PTR)ID_MODE_HUMAN, nullptr, nullptr);

        g_buttonS = CreateWindowA("BUTTON", "I play S", WS_CHILD,
            20, 90, 105, 30, hwnd, (HMENU)(INT_PTR)ID_LETTER_S, nullptr, nullptr);
        g_buttonU = CreateWindowA("BUTTON", "I play U", WS_CHILD,
            130, 90, 105, 30, hwnd, (HMENU)(INT_PTR)ID_LETTER_U, nullptr, nullptr);

        g_status = CreateWindowA("STATIC", "Choose a game", WS_VISIBLE | WS_CHILD | SS_CENTER,
            20, 135, 440, 25, hwnd, nullptr, nullptr, nullptr);

        g_font = CreateFontA(36, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");

        for (int r = 0; r < MAX_ROWS; ++r) {
            for (int c = 0; c < MAX_COLS; ++c) {
                int id = ID_CELL_BASE + r * MAX_COLS + c;
                g_cells[r][c] = CreateWindowA("BUTTON", " ", WS_CHILD,
                    20, 175, 60, 60, hwnd, (HMENU)(INT_PTR)id, nullptr, nullptr);
                SendMessageA(g_cells[r][c], WM_SETFONT, (WPARAM)g_font, TRUE);
            }
        }

        start_game(hwnd, g_last_mode);
        return 0;
    }

    if (msg == WM_COMMAND) {
        int id = LOWORD(wParam);

        if (id > ID_GAME_BASE && id <= ID_GAME_BASE + GAME_INFINITY) {
            g_kind = id - ID_GAME_BASE;
            if (g_kind == GAME_INFINITY && g_last_mode == ID_MODE_AI)
                g_last_mode = ID_MODE_RANDOM;
            start_game(hwnd, g_last_mode);
        }
        else if (id == ID_MODE_AI || id == ID_MODE_HUMAN || id == ID_MODE_RANDOM) {
            g_last_mode = id;
            start_game(hwnd, g_last_mode);
        }
        else if (id == ID_LETTER_S) {
            g_letter1 = 'S';
            start_game(hwnd, g_last_mode);
        }
        else if (id == ID_LETTER_U) {
            g_letter1 = 'U';
            start_game(hwnd, g_last_mode);
        }
        else if (id >= ID_CELL_BASE && id < ID_CELL_BASE + MAX_ROWS * MAX_COLS) {
            int index = id - ID_CELL_BASE;
            handle_cell_click(hwnd, index / MAX_COLS, index % MAX_COLS);
        }
        return 0;
    }

    if (msg == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    WNDCLASSA wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "GamesWindow";
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    RegisterClassA(&wc);

    HWND hwnd = CreateWindowA("GamesWindow", "FCAI Board Games",
        WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 500, 640,
        nullptr, nullptr, hInstance, nullptr);

    ShowWindow(hwnd, nCmdShow);

    MSG msg;
    while (GetMessageA(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}
