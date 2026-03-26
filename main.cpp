/*********************************************************************
 * \file   main.cpp
 * \brief  キーボード入力テストプログラム (C++14, コンソール版)
 *********************************************************************/

#include <windows.h>
#include <cstdio>
#include <string>
#include "keyboard.h"

 //==============================================================================
 // グローバル変数
 //==============================================================================
static bool g_isRunning = true;
static HWND g_hWnd = nullptr;
static HINSTANCE g_hInstance = nullptr;

//==============================================================================
// キー名取得
//==============================================================================
const char* GetKeyName(Key key) {
    switch (key) {
    case Key::A: return "A"; case Key::B: return "B"; case Key::C: return "C";
    case Key::D: return "D"; case Key::E: return "E"; case Key::F: return "F";
    case Key::G: return "G"; case Key::H: return "H"; case Key::I: return "I";
    case Key::J: return "J"; case Key::K: return "K"; case Key::L: return "L";
    case Key::M: return "M"; case Key::N: return "N"; case Key::O: return "O";
    case Key::P: return "P"; case Key::Q: return "Q"; case Key::R: return "R";
    case Key::S: return "S"; case Key::T: return "T"; case Key::U: return "U";
    case Key::V: return "V"; case Key::W: return "W"; case Key::X: return "X";
    case Key::Y: return "Y"; case Key::Z: return "Z";
    case Key::D0: return "0"; case Key::D1: return "1"; case Key::D2: return "2";
    case Key::D3: return "3"; case Key::D4: return "4"; case Key::D5: return "5";
    case Key::D6: return "6"; case Key::D7: return "7"; case Key::D8: return "8";
    case Key::D9: return "9";
    case Key::Space: return "Spc";
    case Key::Enter: return "Ent";
    case Key::Escape: return "Esc";
    case Key::Tab: return "Tab";
    case Key::Backspace: return "BS";
    case Key::LeftShift: return "LS";
    case Key::RightShift: return "RS";
    case Key::LeftControl: return "LC";
    case Key::RightControl: return "RC";
    case Key::LeftAlt: return "LA";
    case Key::RightAlt: return "RA";
    case Key::Up: return "Up";
    case Key::Down: return "Dn";
    case Key::Left: return "Lt";
    case Key::Right: return "Rt";
    case Key::F1: return "F1"; case Key::F2: return "F2"; case Key::F3: return "F3";
    case Key::F4: return "F4"; case Key::F5: return "F5"; case Key::F6: return "F6";
    case Key::F7: return "F7"; case Key::F8: return "F8"; case Key::F9: return "F9";
    case Key::F10: return "F10"; case Key::F11: return "F11"; case Key::F12: return "F12";
    default: return nullptr;
    }
}

//==============================================================================
// コンソール制御
//==============================================================================
void SetCursorPosition(int x, int y) {
    COORD pos;
    pos.X = static_cast<SHORT>(x);
    pos.Y = static_cast<SHORT>(y);
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

void HideCursor() {
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 1;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
}

void ShowCursor() {
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 1;
    info.bVisible = TRUE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
}

//==============================================================================
// ウィンドウプロシージャ
//==============================================================================
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_KEYDOWN:
    case WM_KEYUP:
    case WM_SYSKEYDOWN:
    case WM_SYSKEYUP:
    case WM_ACTIVATEAPP:
        Keyboard::Instance().ProcessMessage(message, wParam, lParam);
        break;

    case WM_DESTROY:
        g_isRunning = false;
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

//==============================================================================
// ウィンドウ作成
//==============================================================================
bool CreateGameWindow() {
    WNDCLASSEX wc;
    ZeroMemory(&wc, sizeof(wc));
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = g_hInstance;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wc.lpszClassName = "KeyboardTestClass";

    if (!RegisterClassEx(&wc)) {
        return false;
    }

    g_hWnd = CreateWindowEx(
        0,
        "KeyboardTestClass",
        "Keyboard Test - Focus Here!",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        350, 150,
        nullptr, nullptr, g_hInstance, nullptr
    );

    if (!g_hWnd) {
        return false;
    }

    ShowWindow(g_hWnd, SW_SHOW);
    UpdateWindow(g_hWnd);

    return true;
}

//==============================================================================
// テスト対象キーリスト
//==============================================================================
static const Key g_testKeys[] = {
    Key::A, Key::B, Key::C, Key::D, Key::E, Key::F, Key::G,
    Key::H, Key::I, Key::J, Key::K, Key::L, Key::M, Key::N,
    Key::O, Key::P, Key::Q, Key::R, Key::S, Key::T, Key::U,
    Key::V, Key::W, Key::X, Key::Y, Key::Z,
    Key::D0, Key::D1, Key::D2, Key::D3, Key::D4,
    Key::D5, Key::D6, Key::D7, Key::D8, Key::D9,
    Key::Space, Key::Enter, Key::Escape, Key::Tab, Key::Backspace,
    Key::LeftShift, Key::RightShift,
    Key::LeftControl, Key::RightControl,
    Key::LeftAlt, Key::RightAlt,
    Key::Up, Key::Down, Key::Left, Key::Right,
    Key::F1, Key::F2, Key::F3, Key::F4, Key::F5, Key::F6,
    Key::F7, Key::F8, Key::F9, Key::F10, Key::F11, Key::F12,
};
static const size_t g_testKeyCount = sizeof(g_testKeys) / sizeof(g_testKeys[0]);

//==============================================================================
// キー収集
//==============================================================================
std::string CollectKeys(bool (Keyboard::* checkFunc)(Key) const) {
    Keyboard& kb = Keyboard::Instance();
    std::string result;
    for (size_t i = 0; i < g_testKeyCount; ++i) {
        if ((kb.*checkFunc)(g_testKeys[i])) {
            const char* name = GetKeyName(g_testKeys[i]);
            if (name != nullptr) {
                if (!result.empty()) {
                    result += " ";
                }
                result += name;
            }
        }
    }
    return result;
}

//==============================================================================
// 描画（24行以内）
//==============================================================================
void Draw() {
    Keyboard& kb = Keyboard::Instance();
    SetCursorPosition(0, 0);

    // 1-3行目: ヘッダー
    printf("============ KEYBOARD TEST =============\n");
    printf(" ESC:Exit | Focus popup window to input \n");
    printf("========================================\n");

    // 4-5行目: PRESSED
    std::string pressed = CollectKeys(&Keyboard::IsPressed);
    printf("PRESS: %-33s\n", pressed.empty() ? "-" : pressed.c_str());

    // 6-7行目: TRIGGER
    std::string trigger = CollectKeys(&Keyboard::IsTrigger);
    printf("TRIG:  %-33s\n", trigger.empty() ? "-" : trigger.c_str());

    // 8-9行目: RELEASE
    std::string release = CollectKeys(&Keyboard::IsRelease);
    printf("REL:   %-33s\n", release.empty() ? "-" : release.c_str());

    // 10行目: 区切り
    printf("========================================\n");

    // 11-13行目: 修飾キー
    printf("Shift[%c][%c] Ctrl[%c][%c] Alt[%c][%c]      \n",
        kb.IsPressed(Key::LeftShift) ? 'L' : ' ',
        kb.IsPressed(Key::RightShift) ? 'R' : ' ',
        kb.IsPressed(Key::LeftControl) ? 'L' : ' ',
        kb.IsPressed(Key::RightControl) ? 'R' : ' ',
        kb.IsPressed(Key::LeftAlt) ? 'L' : ' ',
        kb.IsPressed(Key::RightAlt) ? 'R' : ' ');

    // 14-16行目: 矢印キー（横一列）
    printf("Arrows: [%c][%c][%c][%c]  Any:[%s]        \n",
        kb.IsPressed(Key::Up) ? '^' : ' ',
        kb.IsPressed(Key::Down) ? 'v' : ' ',
        kb.IsPressed(Key::Left) ? '<' : ' ',
        kb.IsPressed(Key::Right) ? '>' : ' ',
        kb.IsAnyKeyPressed() ? "Y" : "N");

    // 17行目: 区切り
    printf("========================================\n");
}

//==============================================================================
// メイン関数
//==============================================================================
int main() {
    g_hInstance = GetModuleHandle(nullptr);

    // コンソール設定（24行 x 42列）
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD bufferSize;
    bufferSize.X = 42;
    bufferSize.Y = 24;
    SetConsoleScreenBufferSize(hOut, bufferSize);

    SMALL_RECT windowSize;
    windowSize.Left = 0;
    windowSize.Top = 0;
    windowSize.Right = 41;
    windowSize.Bottom = 23;
    SetConsoleWindowInfo(hOut, TRUE, &windowSize);

    SetConsoleTitle("Keyboard Test");
    HideCursor();

    // ウィンドウ作成
    if (!CreateGameWindow()) {
        printf("Failed to create window!\n");
        return -1;
    }

    Keyboard::Instance().Initialize();

    // メインループ
    MSG msg;
    ZeroMemory(&msg, sizeof(msg));

    while (g_isRunning) {
        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                g_isRunning = false;
                break;
            }
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        Keyboard::Instance().Update();

        if (Keyboard::Instance().IsTrigger(Key::Escape)) {
            g_isRunning = false;
        }

        Draw();
        Sleep(16);
    }

    ShowCursor();
    return 0;
}
