#pragma once
#include <cstdint>
#include <cmath>

struct Vector3 {
    float x, y, z;
    
    Vector3() : x(0), y(0), z(0) {}
    Vector3(float x, float y, float z) : x(x), y(y), z(z) {}
    
    Vector3 operator+(const Vector3& other) const {
        return Vector3(x + other.x, y + other.y, z + other.z);
    }
    
    Vector3 operator-(const Vector3& other) const {
        return Vector3(x - other.x, y - other.y, z - other.z);
    }
    
    Vector3 operator*(float scalar) const {
        return Vector3(x * scalar, y * scalar, z * scalar);
    }
    
    float Distance(const Vector3& other) const {
        float dx = x - other.x;
        float dy = y - other.y;
        float dz = z - other.z;
        return sqrtf(dx * dx + dy * dy + dz * dz);
    }
    
    float Length() const {
        return sqrtf(x * x + y * y + z * z);
    }
    
    Vector3 Normalize() const {
        float len = Length();
        if (len > 0.0001f) {
            return Vector3(x / len, y / len, z / len);
        }
        return Vector3(0, 0, 0);
    }
};

struct BallData {
    Vector3 position;
    Vector3 velocity;
    Vector3 angularVelocity;
    bool isValid;
    
    BallData() : isValid(false) {}
};

struct PlayerData {
    Vector3 position;
    Vector3 velocity;
    Vector3 rotation;
    Vector3 angularVelocity;
    bool isValid;
    
    PlayerData() : isValid(false) {}
};
