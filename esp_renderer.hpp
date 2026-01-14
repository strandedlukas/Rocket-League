#pragma once
#include <windows.h>
#include "game_data.hpp"
#include <vector>
#include <string>

class ESPRenderer {
public:
    ESPRenderer();
    ~ESPRenderer();
    
    bool Initialize(HWND targetWindow);
    void Shutdown();
    void BeginFrame();
    void EndFrame();
    void DrawBallESP(const BallData& ball, bool enabled);
    void DrawPrediction(const std::vector<Vector3>& trajectory, bool enabled);
    void DrawLine3D(const Vector3& start, const Vector3& end, COLORREF color);
    void DrawText(int x, int y, const char* text, COLORREF color);
    
private:
    HWND targetWindow;
    HDC hdc;
    HDC memDC;
    HBITMAP hBitmap;
    int screenWidth;
    int screenHeight;
    
    bool WorldToScreen(const Vector3& worldPos, int& screenX, int& screenY);
    Vector3 GetCameraMatrix(); // Simplified - would need actual camera matrix from game
};
