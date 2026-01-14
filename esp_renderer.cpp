#include "esp_renderer.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>

ESPRenderer::ESPRenderer() : targetWindow(nullptr), hdc(nullptr), memDC(nullptr), hBitmap(nullptr), screenWidth(0), screenHeight(0) {
}

ESPRenderer::~ESPRenderer() {
    Shutdown();
}

bool ESPRenderer::Initialize(HWND targetWindow) {
    this->targetWindow = targetWindow;
    
    if (!targetWindow) return false;
    
    RECT rect;
    GetClientRect(targetWindow, &rect);
    screenWidth = rect.right - rect.left;
    screenHeight = rect.bottom - rect.top;
    
    if (screenWidth <= 0 || screenHeight <= 0) {
        return false;
    }
    
    // Get device context
    hdc = GetDC(targetWindow);
    if (!hdc) return false;
    
    // Create memory DC for double buffering
    memDC = CreateCompatibleDC(hdc);
    if (!memDC) {
        ReleaseDC(targetWindow, hdc);
        return false;
    }
    
    // Create bitmap for back buffer
    hBitmap = CreateCompatibleBitmap(hdc, screenWidth, screenHeight);
    if (!hBitmap) {
        DeleteDC(memDC);
        ReleaseDC(targetWindow, hdc);
        return false;
    }
    
    SelectObject(memDC, hBitmap);
    
    return true;
}

void ESPRenderer::Shutdown() {
    if (hBitmap) {
        DeleteObject(hBitmap);
        hBitmap = nullptr;
    }
    
    if (memDC) {
        DeleteDC(memDC);
        memDC = nullptr;
    }
    
    if (hdc && targetWindow) {
        ReleaseDC(targetWindow, hdc);
        hdc = nullptr;
    }
    
    targetWindow = nullptr;
}

void ESPRenderer::BeginFrame() {
    if (!memDC) return;
    
    // Clear with transparent background
    HBRUSH brush = CreateSolidBrush(RGB(0, 0, 0));
    RECT rect = {0, 0, screenWidth, screenHeight};
    FillRect(memDC, &rect, brush);
    DeleteObject(brush);
}

void ESPRenderer::EndFrame() {
    if (!hdc || !memDC) return;
    
    // Copy back buffer to screen
    BitBlt(hdc, 0, 0, screenWidth, screenHeight, memDC, 0, 0, SRCCOPY);
}

void ESPRenderer::DrawBallESP(const BallData& ball, bool enabled) {
    if (!enabled || !ball.isValid || !memDC) return;
    
    int screenX, screenY;
    if (!WorldToScreen(ball.position, screenX, screenY)) {
        return;
    }
    
    // Draw green circle around ball
    HPEN pen = CreatePen(PS_SOLID, 3, RGB(0, 255, 0));
    HPEN oldPen = (HPEN)SelectObject(memDC, pen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(memDC, GetStockObject(NULL_BRUSH));
    
    int radius = 30; // Screen space radius
    Ellipse(memDC, screenX - radius, screenY - radius, screenX + radius, screenY + radius);
    
    // Draw line from center to ball
    int centerX = screenWidth / 2;
    int centerY = screenHeight / 2;
    
    MoveToEx(memDC, centerX, centerY, nullptr);
    LineTo(memDC, screenX, screenY);
    
    SelectObject(memDC, oldPen);
    SelectObject(memDC, oldBrush);
    DeleteObject(pen);
    
    // Draw distance text
    char distanceText[64];
    float distance = sqrtf(ball.position.x * ball.position.x + ball.position.y * ball.position.y + ball.position.z * ball.position.z);
    #ifdef _MSC_VER
    sprintf_s(distanceText, sizeof(distanceText), "Ball: %.0f", distance);
    #else
    snprintf(distanceText, sizeof(distanceText), "Ball: %.0f", distance);
    #endif
    DrawText(screenX + 40, screenY, distanceText, RGB(0, 255, 0));
}

void ESPRenderer::DrawPrediction(const std::vector<Vector3>& trajectory, bool enabled) {
    if (!enabled || trajectory.empty() || !memDC) return;
    
    HPEN pen = CreatePen(PS_SOLID, 2, RGB(255, 255, 0)); // Yellow line
    HPEN oldPen = (HPEN)SelectObject(memDC, pen);
    
    int prevX = -1, prevY = -1;
    
    for (size_t i = 0; i < trajectory.size(); i++) {
        int screenX, screenY;
        if (WorldToScreen(trajectory[i], screenX, screenY)) {
            if (prevX >= 0 && prevY >= 0) {
                MoveToEx(memDC, prevX, prevY, nullptr);
                LineTo(memDC, screenX, screenY);
            }
            prevX = screenX;
            prevY = screenY;
        }
    }
    
    // Draw landing point
    if (!trajectory.empty()) {
        int landingX, landingY;
        if (WorldToScreen(trajectory.back(), landingX, landingY)) {
            // Draw landing marker
            HPEN landingPen = CreatePen(PS_SOLID, 3, RGB(255, 0, 0)); // Red for landing
            SelectObject(memDC, landingPen);
            int markerSize = 15;
            MoveToEx(memDC, landingX - markerSize, landingY, nullptr);
            LineTo(memDC, landingX + markerSize, landingY);
            MoveToEx(memDC, landingX, landingY - markerSize, nullptr);
            LineTo(memDC, landingX, landingY + markerSize);
            DeleteObject(landingPen);
        }
    }
    
    SelectObject(memDC, oldPen);
    DeleteObject(pen);
}

void ESPRenderer::DrawLine3D(const Vector3& start, const Vector3& end, COLORREF color) {
    if (!memDC) return;
    
    int startX, startY, endX, endY;
    if (WorldToScreen(start, startX, startY) && WorldToScreen(end, endX, endY)) {
        HPEN pen = CreatePen(PS_SOLID, 2, color);
        HPEN oldPen = (HPEN)SelectObject(memDC, pen);
        
        MoveToEx(memDC, startX, startY, nullptr);
        LineTo(memDC, endX, endY);
        
        SelectObject(memDC, oldPen);
        DeleteObject(pen);
    }
}

void ESPRenderer::DrawText(int x, int y, const char* text, COLORREF color) {
    if (!memDC || !text) return;
    
    SetTextColor(memDC, color);
    SetBkMode(memDC, TRANSPARENT);
    ::TextOutA(memDC, x, y, text, (int)strlen(text));
}

bool ESPRenderer::WorldToScreen(const Vector3& worldPos, int& screenX, int& screenY) {
    // Simplified world-to-screen projection
    // In real implementation, you'd need to read camera matrix from game memory
    
    // For now, use basic projection (this won't be accurate without camera matrix)
    // This is a placeholder - actual implementation requires camera/view matrix
    
    float fov = 90.0f * (3.14159f / 180.0f); // Approximate FOV
    float aspectRatio = (float)screenWidth / (float)screenHeight;
    
    // Simplified projection (not accurate without camera position/rotation)
    // This needs camera matrix from game memory
    screenX = (int)(worldPos.x * 10.0f) + screenWidth / 2;
    screenY = (int)(-worldPos.y * 10.0f) + screenHeight / 2;
    
    // Clamp to screen bounds
    if (screenX < 0) screenX = 0;
    if (screenX > screenWidth) screenX = screenWidth;
    if (screenY < 0) screenY = 0;
    if (screenY > screenHeight) screenY = screenHeight;
    
    return true;
}

Vector3 ESPRenderer::GetCameraMatrix() {
    // Placeholder - would need to read actual camera matrix from game memory
    return Vector3(0, 0, 0);
}
