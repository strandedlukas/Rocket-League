#pragma once
#include "game_data.hpp"
#include <vector>

class BallPrediction {
public:
    struct PredictionPoint {
        Vector3 position;
        float time;
    };
    
    Vector3 PredictLanding(const BallData& ball, float gravity = -650.0f, float maxTime = 5.0f);
    std::vector<PredictionPoint> GenerateTrajectory(const BallData& ball, float gravity = -650.0f, float timeStep = 0.05f, float maxTime = 5.0f);
    
private:
    Vector3 CalculatePositionAtTime(const Vector3& startPos, const Vector3& velocity, float time, float gravity);
    bool WillHitGround(const Vector3& pos, float time, float gravity);
};
