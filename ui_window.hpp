#pragma once
#include <windows.h>

class UIWindow {
public:
    UIWindow();
    ~UIWindow();
    
    bool Create();
    void Show();
    void Hide();
    void Update();
    HWND GetHandle() const { return hwnd; }
    
    // UI State
    bool espBallEnabled;
    bool predictionEnabled;
    bool airDribbleEnabled;
    
    bool ShouldClose() const { return shouldClose; }
    
private:
    HWND hwnd;
    bool shouldClose;
    
    static LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
    void CreateControls();
    void UpdateControls();
    
    HWND espCheckbox;
    HWND predictionCheckbox;
    HWND airDribbleCheckbox;
};
