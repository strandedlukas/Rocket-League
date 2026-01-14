#pragma once
#include "memory.hpp"
#include "game_data.hpp"
#include "offsets.hpp"
#include <cstdint>

class GameReader {
public:
    GameReader(Memory* mem);
    
    BallData ReadBallData();
    PlayerData ReadPlayerData();
    bool IsInGame();
    
private:
    Memory* memory;
    uintptr_t gameBase;
    uintptr_t ballEntityPtr;
    uintptr_t playerEntityPtr;
    
    bool FindPointers();
};
