#ifndef GOD_ABILITIES_H
#define GOD_ABILITIES_H

#include "raylib.h"
#include "raymath.h"
#include "Constants.h"
#include <vector>
#include <cmath>

// Zeus Bolt - Chain lightning projectile
struct ZeusBolt {
    Vector2 position;
    Vector2 velocity;
    float damage;
    int chainsRemaining;
    bool active;
    float lifetime;
    std::vector<int> hitEnemies;  // Track which enemies we've hit
    
    void Init(Vector2 startPos, Vector2 direction, float dmg, int chains) {
        position = startPos;
        velocity = Vector2Scale(Vector2Normalize(direction), 600.0f);  // Fast projectile
        damage = dmg;
        chainsRemaining = chains;
        active = true;
        lifetime = 3.0f;
        hitEnemies.clear();
    }
    
    void Update(float dt) {
        if (!active) return;
        
        position = Vector2Add(position, Vector2Scale(velocity, dt));
        lifetime -= dt;
        
        if (lifetime <= 0.0f) {
            active = false;
        }
    }
    
    void Draw() {
        if (!active) return;
        
        // Electric ball with glow
        Color boltColor = {255, 255, 100, 255};  // Bright yellow
        DrawCircleV(position, 12.0f, Fade(boltColor, 0.3f));  // Glow
        DrawCircleV(position, 8.0f, boltColor);
        DrawCircleV(position, 5.0f, WHITE);  // Core
        
        // Lightning crackle effect
        for (int i = 0; i < 4; i++) {
            float angle = (GetTime() * 10.0f + i * 90.0f) * DEG2RAD;
            Vector2 sparkPos = {
                position.x + cosf(angle) * 10.0f,
                position.y + sinf(angle) * 10.0f
            };
            DrawLineEx(position, sparkPos, 2.0f, Fade(YELLOW, 0.6f));
        }
    }
};

// Blade Rift - Spinning damage field (Ares)
struct BladeRift {
    Vector2 position;
    float damage;
    float damagePerSecond;
    float lifetime;
    float maxLifetime;
    float rotation;
    bool active;
    
    void Init(Vector2 pos, float dps) {
        position = pos;
        damagePerSecond = dps;
        damage = 0.0f;
        maxLifetime = 4.0f;
        lifetime = maxLifetime;
        rotation = 0.0f;
        active = true;
    }
    
    void Update(float dt) {
        if (!active) return;
        
        lifetime -= dt;
        rotation += 360.0f * dt;  // Spin fast
        
        if (lifetime <= 0.0f) {
            active = false;
        }
    }
    
    void Draw() {
        if (!active) return;
        
        float alpha = lifetime / maxLifetime;
        Color bladeColor = {200, 50, 50, (unsigned char)(255 * alpha)};
        
        // Draw 4 spinning blades
        for (int i = 0; i < 4; i++) {
            float angle = (rotation + i * 90.0f) * DEG2RAD;
            float length = 40.0f;
            
            Vector2 start = {
                position.x + cosf(angle) * 10.0f,
                position.y + sinf(angle) * 10.0f
            };
            Vector2 end = {
                position.x + cosf(angle) * length,
                position.y + sinf(angle) * length
            };
            
            DrawLineEx(start, end, 4.0f, bladeColor);
            DrawLineEx(start, end, 2.0f, Fade(RED, alpha));
        }
        
        // Center glow
        DrawCircleV(position, 15.0f, Fade(RED, 0.3f * alpha));
    }
    
    float GetRadius() const {
        return 40.0f;  // Damage radius
    }
};

// Seeking Arrow - Homing projectile (Artemis)
struct SeekingArrow {
    Vector2 position;
    Vector2 velocity;
    float damage;
    int targetEnemyIndex;
    bool active;
    float lifetime;
    bool guaranteedCrit;
    
    void Init(Vector2 startPos, float dmg, int targetIdx) {
        position = startPos;
        velocity = {0, 0};
        damage = dmg;
        targetEnemyIndex = targetIdx;
        active = true;
        lifetime = 5.0f;
        guaranteedCrit = true;
    }
    
    void Update(float dt, Vector2 targetPos) {
        if (!active) return;
        
        lifetime -= dt;
        if (lifetime <= 0.0f) {
            active = false;
            return;
        }
        
        // Home toward target
        Vector2 toTarget = Vector2Subtract(targetPos, position);
        float dist = Vector2Length(toTarget);
        
        if (dist > 5.0f) {
            Vector2 direction = Vector2Normalize(toTarget);
            float speed = 500.0f;
            velocity = Vector2Scale(direction, speed);
        }
        
        position = Vector2Add(position, Vector2Scale(velocity, dt));
    }
    
    void Draw() {
        if (!active) return;
        
        // Green arrow with trail
        Color arrowColor = {50, 255, 100, 255};
        
        // Trail
        if (Vector2Length(velocity) > 0) {
            Vector2 direction = Vector2Normalize(velocity);
            for (int i = 1; i <= 3; i++) {
                Vector2 trailPos = Vector2Subtract(position, Vector2Scale(direction, i * 10.0f));
                float alpha = 1.0f - (i * 0.3f);
                DrawCircleV(trailPos, 6.0f - i * 1.5f, Fade(arrowColor, alpha));
            }
        }
        
        // Arrow head
        DrawCircleV(position, 8.0f, Fade(arrowColor, 0.5f));
        DrawCircleV(position, 6.0f, arrowColor);
        DrawCircleV(position, 3.0f, WHITE);
    }
};

// Frost Blast - Ice explosion (Demeter)
struct FrostBlast {
    Vector2 position;
    float damage;
    float slowPercent;
    float slowDuration;
    float explosionRadius;
    float lifetime;
    float maxLifetime;
    bool active;
    bool hasExploded;
    
    void Init(Vector2 pos, float dmg, float slow, float slowTime) {
        position = pos;
        damage = dmg;
        slowPercent = slow;
        slowDuration = slowTime;
        explosionRadius = 80.0f;
        maxLifetime = 0.5f;  // Quick expansion
        lifetime = maxLifetime;
        active = true;
        hasExploded = false;
    }
    
    void Update(float dt) {
        if (!active) return;
        
        lifetime -= dt;
        
        if (lifetime <= 0.0f) {
            active = false;
        }
    }
    
    void Draw() {
        if (!active) return;
        
        float progress = 1.0f - (lifetime / maxLifetime);
        float currentRadius = explosionRadius * progress;
        float alpha = 1.0f - progress;
        
        Color iceColor = {100, 200, 255, (unsigned char)(200 * alpha)};
        Color whiteColor = {255, 255, 255, (unsigned char)(150 * alpha)};
        
        // Expanding ice circle
        DrawCircleV(position, currentRadius, Fade(iceColor, 0.4f * alpha));
        DrawCircleV(position, currentRadius * 0.7f, Fade(whiteColor, 0.6f * alpha));
        DrawCircleV(position, currentRadius * 0.4f, Fade(iceColor, 0.8f * alpha));
        
        // Ice shards
        for (int i = 0; i < 8; i++) {
            float angle = (i * 45.0f + progress * 360.0f) * DEG2RAD;
            Vector2 shardPos = {
                position.x + cosf(angle) * currentRadius,
                position.y + sinf(angle) * currentRadius
            };
            DrawCircleV(shardPos, 4.0f, Fade(WHITE, alpha));
        }
    }
    
    float GetRadius() const {
        float progress = 1.0f - (lifetime / maxLifetime);
        return explosionRadius * progress;
    }
};

#endif // GOD_ABILITIES_H
