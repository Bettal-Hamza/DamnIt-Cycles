#include "../include/Bullet.h"

void Bullet::Init(Vector2 pos, float angle, int wepIndex, Color wepColor) {
    position = pos;
    velocity = {cosf(angle) * BULLET_SPEED, sinf(angle) * BULLET_SPEED};
    active = true;
    weaponIndex = wepIndex;
    rotation = 0.0f;
    color = wepColor;
    bouncesRemaining = 0;
    hitEnemyIndices.clear();
    damageMultiplier = 1.0f;
    hasSplit = false;
}

void Bullet::Update(float dt) {
    position = Vector2Add(position, Vector2Scale(velocity, dt));
    
    // Spinning effect - faster for weapon 2
    if (weaponIndex == 1) {
        rotation += 720.0f * dt; // 720 degrees per second (2 full rotations)
    } else {
        rotation += 180.0f * dt; // Slower spin for weapon 1
    }
    
    // Deactivate if out of world bounds
    if (position.x < 0 || position.x > WORLD_WIDTH || 
        position.y < 0 || position.y > WORLD_HEIGHT) {
        active = false;
    }
}

void Bullet::Draw() {
    if (weaponIndex == 1) {
        // Weapon 2: Spinning star/cross pattern with trail
        float rot = rotation * DEG2RAD;
        
        // Draw trail effect
        for (int i = 0; i < 3; i++) {
            float alpha = 0.3f - i * 0.1f;
            float size = BULLET_SIZE * (1.0f - i * 0.2f);
            DrawCircleV(position, size, Fade(color, alpha));
        }
        
        // Draw spinning cross/star
        Vector2 points[8];
        for (int i = 0; i < 4; i++) {
            float angle = rot + i * PI / 2.0f;
            float cos_a = cosf(angle);
            float sin_a = sinf(angle);
            
            // Outer points
            points[i * 2] = {
                position.x + cos_a * BULLET_SIZE * 1.5f,
                position.y + sin_a * BULLET_SIZE * 1.5f
            };
            
            // Inner points (between outer points)
            float angle2 = rot + (i + 0.5f) * PI / 2.0f;
            points[i * 2 + 1] = {
                position.x + cosf(angle2) * BULLET_SIZE * 0.5f,
                position.y + sinf(angle2) * BULLET_SIZE * 0.5f
            };
        }
        
        // Draw the star shape
        for (int i = 0; i < 8; i++) {
            int next = (i + 1) % 8;
            DrawTriangle(position, points[i], points[next], color);
        }
        
        // Bright center
        DrawCircleV(position, BULLET_SIZE * 0.4f, WHITE);
        DrawCircleV(position, BULLET_SIZE * 0.2f, color);
        
    } else {
        // Weapon 1: Simple rotating bullet
        DrawCircleV(position, BULLET_SIZE, color);
        DrawCircleV(position, BULLET_SIZE * 0.6f, Fade(WHITE, 0.8f));
        
        // Small rotation indicator
        float rot = rotation * DEG2RAD;
        Vector2 tip = {
            position.x + cosf(rot) * BULLET_SIZE * 0.5f,
            position.y + sinf(rot) * BULLET_SIZE * 0.5f
        };
        DrawCircleV(tip, BULLET_SIZE * 0.2f, ORANGE);
    }
}
