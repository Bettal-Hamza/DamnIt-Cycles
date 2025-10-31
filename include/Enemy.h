#ifndef ENEMY_H
#define ENEMY_H

#include "raylib.h"
#include "raymath.h"
#include "Constants.h"

enum EnemyType {
    ENEMY_NORMAL,    // Standard chaser
    ENEMY_CHARGER,   // Fast, low HP - rushes player
    ENEMY_TANK,      // Slow, high HP - tank enemy
    ENEMY_SHOOTER,   // Fires projectiles at player
    ENEMY_SPLITTER,  // Splits into 2 smaller enemies on death
    ENEMY_HEALER,    // Heals nearby enemies
    ENEMY_TELEPORTER // Blinks around randomly
};

// Enemy projectile for Shooter type
struct EnemyProjectile {
    Vector2 position;
    Vector2 velocity;
    float damage;
    float size;
    bool active;
    
    void Init(Vector2 startPos, Vector2 targetPos, float dmg);
    void Update(float dt);
    void Draw();
    bool CollidesWith(Vector2 point, float radius);
};

struct Enemy {
    Vector2 position;
    Vector2 velocity;
    bool active;
    bool spawned;
    float spawnTimer;
    float size;
    float health;
    float maxHealth;
    float speed;
    float damage;
    int expValue;  // EXP dropped on death
    Color color;
    EnemyType type;  // Enemy type
    
    // Special behavior timers
    float shootTimer;      // For SHOOTER - time between shots
    float teleportTimer;   // For TELEPORTER - time between teleports
    float healTimer;       // For HEALER - time between heals
    bool isSplit;          // For SPLITTER - is this a split child?
    
    void Init(Vector2 playerPos, int level);
    void InitWithType(Vector2 playerPos, int level, EnemyType enemyType);
    void InitAsSplit(Vector2 spawnPos, int level);  // For split enemies
    void TakeDamage(int damage);
    void Update(float dt, Vector2 playerPos);
    void Draw();
    bool CollidesWith(Vector2 point, float radius);
};

#endif // ENEMY_H
