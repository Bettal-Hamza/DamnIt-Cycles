#ifndef BULLET_H
#define BULLET_H

#include "raylib.h"
#include "raymath.h"
#include "Constants.h"
#include <cmath>
#include <vector>

struct Bullet {
    Vector2 position;
    Vector2 velocity;
    bool active;
    int weaponIndex; // Which weapon fired this bullet (0 or 1)
    float rotation; // For spinning effect
    Color color;
    
    // Bouncing projectile tracking
    int bouncesRemaining;
    std::vector<int> hitEnemyIndices;
    float damageMultiplier;
    bool hasSplit;
    
    void Init(Vector2 pos, float angle, int wepIndex, Color wepColor);
    void Update(float dt);
    void Draw();
};

#endif // BULLET_H
