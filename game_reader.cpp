#include "game_reader.hpp"
#include "pattern_scanner.hpp"
#include "offsets.hpp"
#include <iostream>
#include <cstdint>

GameReader::GameReader(Memory* mem) : memory(mem), gameBase(0), ballEntityPtr(0), playerEntityPtr(0) {
    // Attempt to find game base and pointers
    // In production, use pattern scanning here
    gameBase = memory->GetModuleBase("RocketLeague.exe");
    if (gameBase) {
        FindPointers();
    }
}

bool GameReader::FindPointers() {
    // This is simplified - in real implementation, use pattern scanning
    // to find dynamic pointers that change on each game launch
    
    // Example pattern scan would go here
    // For now, we'll try to read from known offset structure
    uintptr_t basePtr = memory->Read<uintptr_t>(gameBase + Offsets::BASE_POINTER);
    if (basePtr) {
        ballEntityPtr = memory->Read<uintptr_t>(basePtr + Offsets::BALL_ENTITY_PTR);
        playerEntityPtr = memory->Read<uintptr_t>(basePtr + Offsets::PLAYER_ENTITY_PTR);
        return ballEntityPtr != 0 && playerEntityPtr != 0;
    }
    return false;
}

BallData GameReader::ReadBallData() {
    BallData ball;
    
    if (!memory || !memory->IsProcessRunning()) {
        return ball;
    }
    
    // Try to refresh pointers if needed
    if (ballEntityPtr == 0) {
        FindPointers();
    }
    
    if (ballEntityPtr == 0) {
        // Fallback: try reading from static offset if pointer chain fails
        if (gameBase) {
            ball.position.x = memory->Read<float>(gameBase + Offsets::BALL_POSITION_X);
            ball.position.y = memory->Read<float>(gameBase + Offsets::BALL_POSITION_Y);
            ball.position.z = memory->Read<float>(gameBase + Offsets::BALL_POSITION_Z);
            ball.velocity.x = memory->Read<float>(gameBase + Offsets::BALL_VELOCITY_X);
            ball.velocity.y = memory->Read<float>(gameBase + Offsets::BALL_VELOCITY_Y);
            ball.velocity.z = memory->Read<float>(gameBase + Offsets::BALL_VELOCITY_Z);
            ball.isValid = ball.position.x != 0 || ball.position.y != 0 || ball.position.z != 0;
        }
    } else {
        // Read from entity pointer
        ball.position.x = memory->Read<float>(ballEntityPtr + Offsets::BALL_POSITION_X);
        ball.position.y = memory->Read<float>(ballEntityPtr + Offsets::BALL_POSITION_Y);
        ball.position.z = memory->Read<float>(ballEntityPtr + Offsets::BALL_POSITION_Z);
        ball.velocity.x = memory->Read<float>(ballEntityPtr + Offsets::BALL_VELOCITY_X);
        ball.velocity.y = memory->Read<float>(ballEntityPtr + Offsets::BALL_VELOCITY_Y);
        ball.velocity.z = memory->Read<float>(ballEntityPtr + Offsets::BALL_VELOCITY_Z);
        ball.isValid = true;
    }
    
    return ball;
}

PlayerData GameReader::ReadPlayerData() {
    PlayerData player;
    
    if (!memory || !memory->IsProcessRunning()) {
        return player;
    }
    
    if (playerEntityPtr == 0) {
        FindPointers();
    }
    
    if (playerEntityPtr == 0) {
        if (gameBase) {
            player.position.x = memory->Read<float>(gameBase + Offsets::PLAYER_POSITION_X);
            player.position.y = memory->Read<float>(gameBase + Offsets::PLAYER_POSITION_Y);
            player.position.z = memory->Read<float>(gameBase + Offsets::PLAYER_POSITION_Z);
            player.velocity.x = memory->Read<float>(gameBase + Offsets::PLAYER_VELOCITY_X);
            player.velocity.y = memory->Read<float>(gameBase + Offsets::PLAYER_VELOCITY_Y);
            player.velocity.z = memory->Read<float>(gameBase + Offsets::PLAYER_VELOCITY_Z);
            player.isValid = true;
        }
    } else {
        player.position.x = memory->Read<float>(playerEntityPtr + Offsets::PLAYER_POSITION_X);
        player.position.y = memory->Read<float>(playerEntityPtr + Offsets::PLAYER_POSITION_Y);
        player.position.z = memory->Read<float>(playerEntityPtr + Offsets::PLAYER_POSITION_Z);
        player.velocity.x = memory->Read<float>(playerEntityPtr + Offsets::PLAYER_VELOCITY_X);
        player.velocity.y = memory->Read<float>(playerEntityPtr + Offsets::PLAYER_VELOCITY_Y);
        player.velocity.z = memory->Read<float>(playerEntityPtr + Offsets::PLAYER_VELOCITY_Z);
        player.rotation.x = memory->Read<float>(playerEntityPtr + Offsets::PLAYER_ROTATION_PITCH);
        player.rotation.y = memory->Read<float>(playerEntityPtr + Offsets::PLAYER_ROTATION_YAW);
        player.rotation.z = memory->Read<float>(playerEntityPtr + Offsets::PLAYER_ROTATION_ROLL);
        player.isValid = true;
    }
    
    return player;
}

bool GameReader::IsInGame() {
    return memory && memory->IsProcessRunning() && (gameBase != 0);
}
