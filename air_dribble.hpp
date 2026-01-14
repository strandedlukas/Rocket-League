#pragma once
#include "game_data.hpp"
#include <windows.h>

class AirDribbleController {
public:
    AirDribbleController();
    
    void Update(const BallData& ball, const PlayerData& player);
    void SetEnabled(bool enabled) { this->enabled = enabled; }
    bool IsEnabled() const { return enabled; }
    
private:
    bool enabled;
    Vector3 targetPosition;
    float lastUpdateTime;
    
    Vector3 CalculateOptimalPosition(const BallData& ball, const PlayerData& player);
    void SimulateInputs(const Vector3& targetPos, const PlayerData& player);
    bool ShouldBoost(const Vector3& targetPos, const PlayerData& player);
    bool ShouldJump(const Vector3& targetPos, const PlayerData& player);
    Vector3 GetCarDirection(const PlayerData& player);
    float CalculateDistanceToTarget(const Vector3& carPos, const Vector3& targetPos);
};
