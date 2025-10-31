#ifndef THUNDER_H
#define THUNDER_H

#include "raylib.h"
#include "raymath.h"
#include <vector>

struct Lightning {
    Vector2 targetPos;
    float timer;
    float damage;
    bool hit;
    float flashTimer;
    std::vector<Vector2> boltPoints;
    int targetEnemyIndex;  // Track which enemy was targeted
    
    void Init(Vector2 target, float dmg, int enemyIndex) {
        targetPos = target;
        damage = dmg;
        targetEnemyIndex = enemyIndex;
        timer = 0.5f;  // Lightning lasts 0.5 seconds
        hit = false;
        flashTimer = 0.0f;
        
        // Generate lightning bolt path (jagged line from top to target)
        boltPoints.clear();
        Vector2 start = {target.x, 50.0f};  // Start from border
        Vector2 end = target;
        
        boltPoints.push_back(start);
        
        // Create jagged path
        int segments = 8;
        for (int i = 1; i < segments; i++) {
            float t = (float)i / segments;
            Vector2 point = Vector2Lerp(start, end, t);
            // Add random offset
            point.x += GetRandomValue(-20, 20);
            boltPoints.push_back(point);
        }
        
        boltPoints.push_back(end);
    }
    
    void Update(float dt) {
        timer -= dt;
        flashTimer += dt;
    }
    
    void Draw() {
        if (timer <= 0) return;
        
        float alpha = timer / 0.5f;  // Fade out
        float flash = (sinf(flashTimer * 50.0f) + 1.0f) / 2.0f;
        
        // Draw warning circle first
        DrawCircleV(targetPos, 25.0f, Fade(YELLOW, 0.3f * alpha));
        
        // Draw lightning bolt
        for (size_t i = 0; i < boltPoints.size() - 1; i++) {
            // Main bolt
            DrawLineEx(boltPoints[i], boltPoints[i + 1], 3.0f, Fade(YELLOW, alpha));
            DrawLineEx(boltPoints[i], boltPoints[i + 1], 1.5f, Fade(WHITE, alpha * flash));
            
            // Side branches
            if (i % 2 == 0 && i > 0) {
                Vector2 branch = {
                    boltPoints[i].x + GetRandomValue(-15, 15),
                    boltPoints[i].y + GetRandomValue(-10, 10)
                };
                DrawLineEx(boltPoints[i], branch, 1.5f, Fade(YELLOW, alpha * 0.6f));
            }
        }
        
        // Impact glow
        DrawCircleV(targetPos, 20.0f * flash, Fade(YELLOW, 0.5f * alpha));
        DrawCircleV(targetPos, 12.0f, Fade(WHITE, 0.8f * alpha));
    }
    
    bool IsExpired() const { return timer <= 0; }
};

#endif // THUNDER_H
