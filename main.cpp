#include <windows.h>
#include <iostream>
#include <vector>
#include "memory.hpp"
#include "game_reader.hpp"
#include "esp_renderer.hpp"
#include "prediction.hpp"
#include "air_dribble.hpp"
#include "ui_window.hpp"

HWND FindRocketLeagueWindow() {
    return FindWindowA(nullptr, "Rocket League");
}

int main() {
    // Initialize components
    Memory memory;
    UIWindow uiWindow;
    ESPRenderer espRenderer;
    GameReader gameReader(&memory);
    BallPrediction prediction;
    AirDribbleController airDribble;
    
    // Create UI
    if (!uiWindow.Create()) {
        MessageBoxA(nullptr, "Failed to create UI window", "Error", MB_OK);
        return 1;
    }
    
    uiWindow.Show();
    
    // Try to attach to Rocket League process
    bool attached = false;
    HWND gameWindow = nullptr;
    
    std::cout << "Looking for Rocket League process...\n";
    
    // Main loop
    while (!uiWindow.ShouldClose()) {
        // Update UI messages
        uiWindow.Update();
        
        // Try to attach if not already attached
        if (!attached) {
            if (memory.AttachProcess("RocketLeague.exe")) {
                attached = true;
                std::cout << "Successfully attached to Rocket League!\n";
                
                gameWindow = FindRocketLeagueWindow();
                if (gameWindow) {
                    espRenderer.Initialize(gameWindow);
                }
            } else {
                Sleep(1000); // Wait 1 second before retry
                continue;
            }
        }
        
        // Check if process is still running
        if (!memory.IsProcessRunning()) {
            attached = false;
            espRenderer.Shutdown();
            gameWindow = nullptr;
            std::cout << "Rocket League process closed.\n";
            continue;
        }
        
        // Read game data
        BallData ball = gameReader.ReadBallData();
        PlayerData player = gameReader.ReadPlayerData();
        
        // Update ESP rendering
        if (gameWindow && IsWindowVisible(gameWindow)) {
            espRenderer.BeginFrame();
            
            // Draw ball ESP
            if (uiWindow.espBallEnabled && ball.isValid) {
                espRenderer.DrawBallESP(ball, true);
            }
            
            // Draw prediction
            if (uiWindow.predictionEnabled && ball.isValid) {
                auto trajectory = prediction.GenerateTrajectory(ball);
                std::vector<Vector3> trajPoints;
                for (const auto& pt : trajectory) {
                    trajPoints.push_back(pt.position);
                }
                espRenderer.DrawPrediction(trajPoints, true);
            }
            
            espRenderer.EndFrame();
        }
        
        // Update air dribble
        if (uiWindow.airDribbleEnabled) {
            airDribble.SetEnabled(true);
            airDribble.Update(ball, player);
        } else {
            airDribble.SetEnabled(false);
        }
        
        // Small delay to prevent high CPU usage
        Sleep(16); // ~60 FPS update rate
    }
    
    // Cleanup
    espRenderer.Shutdown();
    
    return 0;
}
