#ifndef TORNADO_H
#define TORNADO_H

#include "raylib.h"
#include "raymath.h"
#include "Constants.h"

struct Tornado {
    Vector2 position;
    Vector2 velocity;
    Vector2 direction;
    float timer;
    float damage;
    float size;
    float rotation;
    float damageTimer;  // Cooldown between damage ticks
    
    // Sprite animation (2x2 sprite sheet = 4 frames)
    int currentFrame;
    float frameTimer;
    static constexpr int FRAME_COUNT = 4;
    static constexpr int COLUMNS = 2;
    static constexpr int ROWS = 2;
    static constexpr float FRAME_SPEED = 0.2f;  // 5 FPS animation
    
    void Init(Vector2 startPos, Vector2 targetPos) {
        position = startPos;
        Vector2 dir = Vector2Subtract(targetPos, startPos);
        if (Vector2Length(dir) > 0) {
            direction = Vector2Normalize(dir);
        } else {
            direction = {1, 0};
        }
        velocity = Vector2Scale(direction, 180.0f);  // Move in straight line
        timer = 3.5f;  // Lasts 3.5 seconds
        damage = 8.0f;  // Damage per tick
        size = 35.0f;
        rotation = 0.0f;
        damageTimer = 0.0f;
        
        // Animation init
        currentFrame = 0;
        frameTimer = 0.0f;
    }
    
    void Update(float dt) {
        timer -= dt;
        damageTimer -= dt;
        // Removed rotation for sprite version
        
        // Animate sprite frames: UL -> UR -> DL -> DR at 5 FPS
        frameTimer += dt;
        if (frameTimer >= FRAME_SPEED) {
            frameTimer = 0.0f;
            currentFrame = (currentFrame + 1) % FRAME_COUNT;
        }
        
        // Move in direction
        position = Vector2Add(position, Vector2Scale(velocity, dt));
        
        // Bounce off borders
        if (position.x < BORDER_SIZE || position.x > WINDOW_WIDTH - BORDER_SIZE) {
            velocity.x *= -1;
            direction.x *= -1;
        }
        if (position.y < BORDER_SIZE || position.y > WINDOW_HEIGHT - BORDER_SIZE) {
            velocity.y *= -1;
            direction.y *= -1;
        }
    }
    
    void Draw();  // Moved to .cpp for sprite sheet rendering
    
    bool CollidesWith(Vector2 point, float radius) const {
        return CheckCollisionCircles(position, size, point, radius);
    }
    
    bool IsExpired() const { return timer <= 0; }
};

#endif // TORNADO_H
