#ifndef BOSS_H
#define BOSS_H

#include "raylib.h"
#include "raymath.h"
#include "Constants.h"
#include "Bullet.h"
#include "Enemy.h"
#include <vector>

enum BossType {
    BOSS_CRUSHER,      // 5 min: Giant tank with slam attacks and knockback waves
    BOSS_SWARM_LORD,   // 10 min: Spawns minions and shoots spread patterns
    BOSS_REAPER        // 15 min: Fast teleporter with homing attacks
};

enum BossPhase {
    PHASE_1,  // Normal phase
    PHASE_2   // Enraged phase (50% HP)
};

// Boss projectile (different from player bullets)
struct BossProjectile {
    Vector2 position;
    Vector2 velocity;
    float damage;
    float size;
    Color color;
    bool active;
    float lifetime;
    
    void Init(Vector2 pos, Vector2 vel, float dmg, Color col = RED) {
        position = pos;
        velocity = vel;
        damage = dmg;
        size = 12.0f;
        color = col;
        active = true;
        lifetime = 5.0f;
    }
    
    void Update(float dt) {
        if (!active) return;
        position = Vector2Add(position, Vector2Scale(velocity, dt));
        lifetime -= dt;
        if (lifetime <= 0) active = false;
        
        // Deactivate if outside borders
        if (position.x < BORDER_SIZE || position.x > WORLD_WIDTH - BORDER_SIZE ||
            position.y < BORDER_SIZE || position.y > WORLD_HEIGHT - BORDER_SIZE) {
            active = false;
        }
    }
    
    void Draw() {
        if (!active) return;
        // Glowing projectile
        DrawCircleV(position, size * 1.5f, Fade(color, 0.3f));
        DrawCircleV(position, size, color);
        DrawCircleV(position, size * 0.5f, WHITE);
    }
    
    bool CollidesWith(Vector2 point, float radius) {
        return Vector2Distance(position, point) < (size + radius);
    }
};

struct Boss {
    BossType type;
    BossPhase phase;
    Vector2 position;
    Vector2 velocity;
    float size;
    float health;
    float maxHealth;
    float speed;
    float damage;
    Color color;
    bool active;
    bool defeated;
    
    // Attack timers
    float attackTimer;
    float attackCooldown;
    float specialAttackTimer;
    float specialAttackCooldown;
    
    // Movement/behavior
    float moveTimer;
    float moveDuration;
    Vector2 targetPos;
    
    // Animation
    float animTimer;
    float flashTimer;  // Damage flash
    
    // Minions (for Swarm Lord)
    int minionsSpawned;
    
    void Init(BossType bossType, Vector2 playerPos);
    void Update(float dt, Vector2 playerPos, std::vector<BossProjectile>& projectiles, std::vector<Enemy>& minions);
    void TakeDamage(float dmg);
    void Draw();
    bool CollidesWith(Vector2 point, float radius);
    
private:
    // Boss-specific attacks
    void CrusherAttack(Vector2 playerPos, std::vector<BossProjectile>& projectiles);
    void SwarmLordAttack(Vector2 playerPos, std::vector<BossProjectile>& projectiles, std::vector<Enemy>& minions);
    void ReaperAttack(Vector2 playerPos, std::vector<BossProjectile>& projectiles);
};

#endif // BOSS_H
