#include "prediction.hpp"
#include <algorithm>
#include <cmath>
#include <vector>

Vector3 BallPrediction::CalculatePositionAtTime(const Vector3& startPos, const Vector3& velocity, float time, float gravity) {
    Vector3 position;
    position.x = startPos.x + velocity.x * time;
    position.y = startPos.y + velocity.y * time;
    position.z = startPos.z + velocity.z * time + 0.5f * gravity * time * time;
    return position;
}

Vector3 BallPrediction::PredictLanding(const BallData& ball, float gravity, float maxTime) {
    if (!ball.isValid) return Vector3();
    
    // Ball radius in Rocket League is approximately 92.75 units
    float ballRadius = 92.75f;
    float groundZ = ballRadius; // Ground level
    
    // Simple trajectory calculation
    float timeStep = 0.01f;
    float currentTime = 0.0f;
    Vector3 currentPos = ball.position;
    Vector3 currentVel = ball.velocity;
    
    while (currentTime < maxTime) {
        Vector3 nextPos = CalculatePositionAtTime(ball.position, ball.velocity, currentTime + timeStep, gravity);
        
        // Check if ball hits ground
        if (nextPos.z <= groundZ) {
            // Interpolate for more accurate landing position
            float t = (groundZ - currentPos.z) / (nextPos.z - currentPos.z);
            if (t > 0 && t < 1) {
                float landingTime = currentTime + timeStep * t;
                return CalculatePositionAtTime(ball.position, ball.velocity, landingTime, gravity);
            }
            return nextPos;
        }
        
        currentPos = nextPos;
        currentTime += timeStep;
        
        // Check if ball is moving upward and will never come down (shouldn't happen in RL)
        if (currentVel.z > 0 && currentTime > 1.0f) {
            break;
        }
    }
    
    return Vector3(); // No landing found in time limit
}

std::vector<BallPrediction::PredictionPoint> BallPrediction::GenerateTrajectory(
    const BallData& ball, float gravity, float timeStep, float maxTime) {
    
    std::vector<PredictionPoint> trajectory;
    
    if (!ball.isValid) return trajectory;
    
    float ballRadius = 92.75f;
    float groundZ = ballRadius;
    
    for (float t = 0.0f; t < maxTime; t += timeStep) {
        Vector3 pos = CalculatePositionAtTime(ball.position, ball.velocity, t, gravity);
        
        PredictionPoint point;
        point.position = pos;
        point.time = t;
        trajectory.push_back(point);
        
        // Stop if we hit ground
        if (pos.z <= groundZ) {
            break;
        }
    }
    
    return trajectory;
}

bool BallPrediction::WillHitGround(const Vector3& pos, float time, float gravity) {
    float ballRadius = 92.75f;
    return pos.z <= ballRadius;
}
