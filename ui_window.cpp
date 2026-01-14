#include "ui_window.hpp"
#include <windows.h>
#include <commctrl.h>

UIWindow* g_uiWindow = nullptr;

UIWindow::UIWindow() : hwnd(nullptr), shouldClose(false), 
    espBallEnabled(false), predictionEnabled(false), airDribbleEnabled(false),
    espCheckbox(nullptr), predictionCheckbox(nullptr), airDribbleCheckbox(nullptr) {
    g_uiWindow = this;
}

UIWindow::~UIWindow() {
    if (hwnd) {
        DestroyWindow(hwnd);
    }
    g_uiWindow = nullptr;
}

LRESULT CALLBACK UIWindow::WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    if (!g_uiWindow) return DefWindowProc(hwnd, uMsg, wParam, lParam);
    
    switch (uMsg) {
        case WM_COMMAND: {
            WORD id = LOWORD(wParam);
            WORD cmd = HIWORD(wParam);
            
            if (cmd == BN_CLICKED) {
                if (id == 1001) { // ESP Ball checkbox
                    g_uiWindow->espBallEnabled = !g_uiWindow->espBallEnabled;
                    CheckDlgButton(hwnd, 1001, g_uiWindow->espBallEnabled ? BST_CHECKED : BST_UNCHECKED);
                }
                else if (id == 1002) { // Prediction checkbox
                    g_uiWindow->predictionEnabled = !g_uiWindow->predictionEnabled;
                    CheckDlgButton(hwnd, 1002, g_uiWindow->predictionEnabled ? BST_CHECKED : BST_UNCHECKED);
                }
                else if (id == 1003) { // Air Dribble checkbox
                    g_uiWindow->airDribbleEnabled = !g_uiWindow->airDribbleEnabled;
                    CheckDlgButton(hwnd, 1003, g_uiWindow->airDribbleEnabled ? BST_CHECKED : BST_UNCHECKED);
                }
            }
            return 0;
        }
        
        case WM_CLOSE:
            g_uiWindow->shouldClose = true;
            ShowWindow(hwnd, SW_HIDE);
            return 0;
            
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

bool UIWindow::Create() {
    const char* className = "RocketLeagueCheatUI";
    
    WNDCLASSEXA wc = {};
    wc.cbSize = sizeof(WNDCLASSEXA);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = GetModuleHandle(nullptr);
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = className;
    
    if (!RegisterClassExA(&wc)) {
        return false;
    }
    
    hwnd = CreateWindowExA(
        0,
        className,
        "Rocket League External Cheat",
        WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT,
        350, 200,
        nullptr,
        nullptr,
        GetModuleHandle(nullptr),
        nullptr
    );
    
    if (!hwnd) {
        return false;
    }
    
    CreateControls();
    return true;
}

void UIWindow::CreateControls() {
    // ESP Ball checkbox
    espCheckbox = CreateWindowA(
        "BUTTON",
        "ESP Ball (Green Highlight)",
        WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX,
        20, 20, 250, 25,
        hwnd,
        (HMENU)1001,
        GetModuleHandle(nullptr),
        nullptr
    );
    
    // Prediction checkbox
    predictionCheckbox = CreateWindowA(
        "BUTTON",
        "Ball Prediction",
        WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX,
        20, 55, 250, 25,
        hwnd,
        (HMENU)1002,
        GetModuleHandle(nullptr),
        nullptr
    );
    
    // Air Dribble checkbox
    airDribbleCheckbox = CreateWindowA(
        "BUTTON",
        "Auto Air Dribble",
        WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX,
        20, 90, 250, 25,
        hwnd,
        (HMENU)1003,
        GetModuleHandle(nullptr),
        nullptr
    );
    
    // Status label
    CreateWindowA(
        "STATIC",
        "External Memory Reader Active",
        WS_VISIBLE | WS_CHILD | SS_LEFT,
        20, 130, 300, 20,
        hwnd,
        nullptr,
        GetModuleHandle(nullptr),
        nullptr
    );
}

void UIWindow::UpdateControls() {
    CheckDlgButton(hwnd, 1001, espBallEnabled ? BST_CHECKED : BST_UNCHECKED);
    CheckDlgButton(hwnd, 1002, predictionEnabled ? BST_CHECKED : BST_UNCHECKED);
    CheckDlgButton(hwnd, 1003, airDribbleEnabled ? BST_CHECKED : BST_UNCHECKED);
}

void UIWindow::Show() {
    if (hwnd) {
        ShowWindow(hwnd, SW_SHOW);
        UpdateWindow(hwnd);
    }
}

void UIWindow::Hide() {
    if (hwnd) {
        ShowWindow(hwnd, SW_HIDE);
    }
}

void UIWindow::Update() {
    MSG msg;
    while (PeekMessage(&msg, hwnd, 0, 0, PM_REMOVE)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
}
