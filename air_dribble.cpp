#include "air_dribble.hpp"
#include "game_data.hpp"
#include <cmath>
#include <algorithm>
#include <windows.h>

AirDribbleController::AirDribbleController() : enabled(false), lastUpdateTime(0.0f) {
}

void AirDribbleController::Update(const BallData& ball, const PlayerData& player) {
    if (!enabled || !ball.isValid || !player.isValid) {
        return;
    }
    
    // Calculate where we want to be relative to the ball
    targetPosition = CalculateOptimalPosition(ball, player);
    
    // Simulate inputs to get to target position
    SimulateInputs(targetPosition, player);
}

Vector3 AirDribbleController::CalculateOptimalPosition(const BallData& ball, const PlayerData& player) {
    // Target position is slightly below and behind the ball (for air dribble setup)
    // We want to be in a position where we can push the ball upward
    
    Vector3 ballToCar = player.position - ball.position;
    float distance = ballToCar.Length();
    
    // Ideal distance for air dribble is around 200-300 units
    float idealDistance = 250.0f;
    
    // If too far, move closer
    if (distance > idealDistance * 2) {
        // Move towards ball
        Vector3 direction = ballToCar.Normalize();
        return ball.position + direction * idealDistance;
    }
    
    // Calculate ball's forward direction (where it's moving)
    Vector3 ballForward = ball.velocity.Normalize();
    if (ballForward.Length() < 0.1f) {
        // Ball is stationary, use car's approach direction
        ballForward = ballToCar.Normalize();
    }
    
    // Position slightly behind and below the ball
    Vector3 targetOffset = ballForward * -150.0f; // Behind
    targetOffset.z = -100.0f; // Below
    
    Vector3 target = ball.position + targetOffset;
    
    // Adjust based on ball velocity - if ball is moving up, position higher
    if (ball.velocity.z > 100) {
        target.z += 50.0f;
    }
    
    return target;
}

void AirDribbleController::SimulateInputs(const Vector3& targetPos, const PlayerData& player) {
    // Calculate direction to target
    Vector3 toTarget = targetPos - player.position;
    float distance = toTarget.Length();
    
    if (distance < 10.0f) {
        // Already at target, maintain position
        return;
    }
    
    Vector3 direction = toTarget.Normalize();
    Vector3 carDir = GetCarDirection(player);
    
    // Calculate angle between car direction and target direction
    float dotProduct = carDir.x * direction.x + carDir.y * direction.y + carDir.z * direction.z;
    float angle = acosf(std::clamp(dotProduct, -1.0f, 1.0f));
    
    // Determine inputs needed
    bool shouldBoost = ShouldBoost(targetPos, player);
    bool shouldJump = ShouldJump(targetPos, player);
    
    // Calculate pitch, yaw, roll adjustments needed
    // This is simplified - real implementation would use proper quaternion/euler math
    
    // For external cheat, we would need to write to input memory
    // This is more complex and requires finding input offsets
    // For now, this is the logic - actual input writing would go in a separate function
    
    // Note: External input writing is difficult - may need to use SendInput or find input buffer offsets
}

Vector3 AirDribbleController::GetCarDirection(const PlayerData& player) {
    // Convert rotation angles to forward direction vector
    float pitch = player.rotation.x * (3.14159f / 180.0f);
    float yaw = player.rotation.y * (3.14159f / 180.0f);
    
    Vector3 forward;
    forward.x = cosf(yaw) * cosf(pitch);
    forward.y = sinf(yaw) * cosf(pitch);
    forward.z = sinf(pitch);
    
    return forward.Normalize();
}

bool AirDribbleController::ShouldBoost(const Vector3& targetPos, const PlayerData& player) {
    float distance = CalculateDistanceToTarget(player.position, targetPos);
    Vector3 toTarget = (targetPos - player.position).Normalize();
    Vector3 carDir = GetCarDirection(player);
    
    // Boost if we're far from target and roughly facing it
    float alignment = toTarget.x * carDir.x + toTarget.y * carDir.y + toTarget.z * carDir.z;
    return distance > 200.0f && alignment > 0.7f;
}

bool AirDribbleController::ShouldJump(const Vector3& targetPos, const PlayerData& player) {
    // Jump if target is above us and we're on ground
    float heightDiff = targetPos.z - player.position.z;
    bool onGround = player.position.z < 200.0f; // Approximate ground check
    
    return onGround && heightDiff > 100.0f;
}

float AirDribbleController::CalculateDistanceToTarget(const Vector3& carPos, const Vector3& targetPos) {
    return carPos.Distance(targetPos);
}
