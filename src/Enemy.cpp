#include "../include/Enemy.h"

// EnemyProjectile implementation
void EnemyProjectile::Init(Vector2 startPos, Vector2 targetPos, float dmg) {
    position = startPos;
    damage = dmg;
    size = 8.0f;
    active = true;
    
    // Calculate velocity towards target
    Vector2 direction = Vector2Subtract(targetPos, startPos);
    direction = Vector2Normalize(direction);
    velocity = Vector2Scale(direction, 300.0f);  // Projectile speed
}

void EnemyProjectile::Update(float dt) {
    position = Vector2Add(position, Vector2Scale(velocity, dt));
    
    // Deactivate if out of world bounds
    if (position.x < 0 || position.x > WORLD_WIDTH ||
        position.y < 0 || position.y > WORLD_HEIGHT) {
        active = false;
    }
}

void EnemyProjectile::Draw() {
    // Bright warning glow (player bullets don't have this)
    DrawCircleV(position, size * 1.8f, Fade(RED, 0.15f));
    DrawCircleV(position, size * 1.3f, Fade(PURPLE, 0.4f));
    
    // Main projectile
    DrawCircleV(position, size, PURPLE);
    DrawCircleV(position, size * 0.6f, VIOLET);
    
    // Danger indicator (small red dot)
    DrawCircleV(position, size * 0.3f, RED);
}

bool EnemyProjectile::CollidesWith(Vector2 point, float radius) {
    return CheckCollisionCircles(position, size, point, radius);
}

void Enemy::Init(Vector2 playerPos, int level) {
    // Random type selection with adjusted probabilities
    int roll = GetRandomValue(1, 100);
    EnemyType enemyType;
    if (roll <= 35) enemyType = ENEMY_NORMAL;        // 35%
    else if (roll <= 55) enemyType = ENEMY_CHARGER;  // 20%
    else if (roll <= 70) enemyType = ENEMY_TANK;     // 15%
    else if (roll <= 80) enemyType = ENEMY_SHOOTER;  // 10%
    else if (roll <= 88) enemyType = ENEMY_SPLITTER; // 8%
    else if (roll <= 95) enemyType = ENEMY_HEALER;   // 7%
    else enemyType = ENEMY_TELEPORTER;               // 5%
    
    InitWithType(playerPos, level, enemyType);
}

void Enemy::InitWithType(Vector2 playerPos, int level, EnemyType enemyType) {
    type = enemyType;
    
    // Spawn randomly in huge world around player (not at far edges)
    // Spawn within a reasonable range of player (500-800 units away)
    float angle = GetRandomValue(0, 360) * DEG2RAD;
    float distance = (float)GetRandomValue(500, 800);
    position.x = playerPos.x + cosf(angle) * distance;
    position.y = playerPos.y + sinf(angle) * distance;
    
    // Clamp to world bounds
    float minX = BORDER_SIZE + 50;
    float maxX = WORLD_WIDTH - BORDER_SIZE - 50;
    float minY = BORDER_SIZE + 50;
    float maxY = WORLD_HEIGHT - BORDER_SIZE - 50;
    
    if (position.x < minX) position.x = minX;
    if (position.x > maxX) position.x = maxX;
    if (position.y < minY) position.y = minY;
    if (position.y > maxY) position.y = maxY;
    
    velocity = {0, 0};
    active = true;
    spawned = false;
    spawnTimer = 0.0f;
    shootTimer = 0.0f;
    teleportTimer = 0.0f;
    healTimer = 0.0f;
    isSplit = false;
    
    // Type-specific stats (normalized to 1-100 scale)
    switch(type) {
        case ENEMY_CHARGER:
            // Fast, low HP, high damage
            size = ENEMY_SIZE * 0.8f;
            maxHealth = 25.0f + (level - 1) * 8.0f;  // 25-89 HP (was 12/level)
            speed = (BASE_ENEMY_SPEED + (level - 1) * 8.0f) * 1.8f;  // 80% faster
            damage = 20.0f + (level - 1) * 5.0f;  // 20-60 damage (was 8/level)
            expValue = 15 + (level - 1) * 4;  // More EXP
            color = ORANGE;  // Orange for chargers
            break;
            
        case ENEMY_TANK:
            // Slow, high HP, medium damage
            size = ENEMY_SIZE * 1.3f;
            maxHealth = 120.0f + (level - 1) * 45.0f;  // 120-480 HP (was 75/level)
            speed = (BASE_ENEMY_SPEED + (level - 1) * 8.0f) * 0.5f;  // 50% slower
            damage = 15.0f + (level - 1) * 4.0f;  // 15-47 damage (was 7/level)
            expValue = 25 + (level - 1) * 6;  // Much more EXP
            color = DARKBLUE;  // Blue for tanks
            break;
            
        case ENEMY_SHOOTER:
            // Medium HP, slow, shoots projectiles
            size = ENEMY_SIZE * 0.9f;
            maxHealth = 35.0f + (level - 1) * 12.0f;  // 35-131 HP (was 20/level)
            speed = (BASE_ENEMY_SPEED + (level - 1) * 8.0f) * 0.6f;  // 40% slower
            damage = 12.0f + (level - 1) * 4.0f;  // 12-44 damage (was 6/level)
            expValue = 18 + (level - 1) * 5;
            color = PURPLE;
            shootTimer = (float)GetRandomValue(10, 20) / 10.0f;  // Random initial delay
            break;
            
        case ENEMY_SPLITTER:
            // Medium HP, splits into 2 on death
            size = ENEMY_SIZE;
            maxHealth = 50.0f + (level - 1) * 18.0f;  // 50-194 HP (was 30/level)
            speed = BASE_ENEMY_SPEED + (level - 1) * 8.0f;
            damage = 14.0f + (level - 1) * 4.5f;  // 14-50 damage (was 7/level)
            expValue = 20 + (level - 1) * 5;
            color = PINK;
            break;
            
        case ENEMY_HEALER:
            // Low HP, slow, heals nearby enemies
            size = ENEMY_SIZE * 0.85f;
            maxHealth = 25.0f + (level - 1) * 10.0f;  // 25-105 HP (was 15/level)
            speed = (BASE_ENEMY_SPEED + (level - 1) * 8.0f) * 0.7f;  // 30% slower
            damage = 12.0f + (level - 1) * 4.0f;  // 12-44 damage (was 6/level)
            expValue = 22 + (level - 1) * 6;  // Priority target
            color = GREEN;
            healTimer = 2.0f;  // Initial delay before first heal
            break;
            
        case ENEMY_TELEPORTER:
            // Medium HP, teleports around
            size = ENEMY_SIZE * 0.95f;
            maxHealth = 40.0f + (level - 1) * 14.0f;  // 40-152 HP (was 22/level)
            speed = (BASE_ENEMY_SPEED + (level - 1) * 8.0f) * 1.2f;  // 20% faster
            damage = 16.0f + (level - 1) * 5.0f;  // 16-56 damage (was 8/level)
            expValue = 24 + (level - 1) * 6;
            color = VIOLET;
            teleportTimer = (float)GetRandomValue(30, 50) / 10.0f;  // Random initial delay
            break;
            
        case ENEMY_NORMAL:
        default:
            // Standard stats
            size = ENEMY_SIZE;
            maxHealth = 40.0f + (level - 1) * 15.0f;  // 40-160 HP (was 50 + 25/level)
            speed = BASE_ENEMY_SPEED + (level - 1) * 8.0f;
            damage = 15.0f + (level - 1) * 4.5f;  // 15-51 damage (was 7/level)
            expValue = 10 + (level - 1) * 3;
            
            // Random color for normal enemies
            int colorType = (level - 1) / 3;
            switch(colorType % 3) {
                case 0: color = RED; break;
                case 1: color = MAROON; break;
                case 2: color = DARKPURPLE; break;
            }
            break;
    }
    
    health = maxHealth;
}

void Enemy::InitAsSplit(Vector2 spawnPos, int level) {
    type = ENEMY_NORMAL;  // Split enemies become normal type
    position = spawnPos;
    velocity = {0, 0};
    active = true;
    spawned = true;  // Immediately spawned
    spawnTimer = SPAWN_WARNING_TIME;
    isSplit = true;
    
    // Smaller and weaker than normal (normalized to 1-100 scale)
    size = ENEMY_SIZE * 0.6f;
    maxHealth = (25.0f + (level - 1) * 12.0f);  // Same as charger HP
    health = maxHealth;
    speed = (BASE_ENEMY_SPEED + (level - 1) * 10.0f) * 1.3f;  // Faster
    damage = (15.0f + (level - 1) * 7.0f) * 0.7f;  // 70% of normal damage
    expValue = (10 + (level - 1) * 3) / 2;  // Half EXP
    color = LIGHTGRAY;
    
    shootTimer = 0.0f;
    teleportTimer = 0.0f;
    healTimer = 0.0f;
}

void Enemy::TakeDamage(int damage) {
    health -= damage;
    if (health <= 0) {
        active = false;
    }
}

void Enemy::Update(float dt, Vector2 playerPos) {
    if (!spawned) {
        spawnTimer += dt;
        if (spawnTimer >= SPAWN_WARNING_TIME) {
            spawned = true;
        }
        return;
    }
    
    // Update special behavior timers
    if (type == ENEMY_SHOOTER) {
        shootTimer += dt;
    } else if (type == ENEMY_TELEPORTER) {
        teleportTimer += dt;
    } else if (type == ENEMY_HEALER) {
        healTimer += dt;
    }
    
    // Special movement for certain types
    if (type == ENEMY_SHOOTER) {
        // Shooters keep distance from player
        float distToPlayer = Vector2Distance(position, playerPos);
        if (distToPlayer < 200.0f) {
            // Move away from player
            Vector2 direction = Vector2Subtract(position, playerPos);
            direction = Vector2Normalize(direction);
            velocity = Vector2Scale(direction, speed);
        } else if (distToPlayer > 350.0f) {
            // Move closer to player
            Vector2 direction = Vector2Subtract(playerPos, position);
            direction = Vector2Normalize(direction);
            velocity = Vector2Scale(direction, speed);
        } else {
            // Strafe around player
            Vector2 direction = Vector2Subtract(playerPos, position);
            direction = Vector2Normalize(direction);
            // Perpendicular movement
            velocity = {-direction.y * speed, direction.x * speed};
        }
    } else if (type == ENEMY_HEALER) {
        // Healers try to stay behind other enemies
        float distToPlayer = Vector2Distance(position, playerPos);
        if (distToPlayer < 150.0f) {
            // Move away from player
            Vector2 direction = Vector2Subtract(position, playerPos);
            direction = Vector2Normalize(direction);
            velocity = Vector2Scale(direction, speed);
        } else {
            // Slow approach
            Vector2 direction = Vector2Subtract(playerPos, position);
            direction = Vector2Normalize(direction);
            velocity = Vector2Scale(direction, speed * 0.5f);
        }
    } else {
        // Standard movement - chase player
        Vector2 direction = Vector2Subtract(playerPos, position);
        direction = Vector2Normalize(direction);
        velocity = Vector2Scale(direction, speed);
    }
    
    position = Vector2Add(position, Vector2Scale(velocity, dt));
    
    // Keep inside huge world borders
    float minX = BORDER_SIZE + size;
    float maxX = WORLD_WIDTH - BORDER_SIZE - size;
    float minY = BORDER_SIZE + size;
    float maxY = WORLD_HEIGHT - BORDER_SIZE - size;
    
    if (position.x < minX) position.x = minX;
    if (position.x > maxX) position.x = maxX;
    if (position.y < minY) position.y = minY;
    if (position.y > maxY) position.y = maxY;
}

void Enemy::Draw() {
    if (!spawned) {
        // Draw warning indicator
        float alpha = (sinf(spawnTimer * 5.0f) + 1.0f) / 2.0f; // Pulsing effect
        DrawCircleV(position, size * 2.0f, Fade(YELLOW, alpha * 0.5f));
        DrawCircleLinesV(position, size * 2.0f, Fade(ORANGE, alpha));
        DrawCircleLinesV(position, size * 1.5f, Fade(RED, alpha));
        
        // Draw warning symbol
        DrawText("!", (int)position.x - 8, (int)position.y - 15, 30, Fade(RED, alpha));
        return;
    }
    
    // Draw based on enemy type
    switch(type) {
        case ENEMY_CHARGER: {
            // Charger: Triangle shape with motion lines
            DrawCircleV(position, size, color);
            DrawCircleV(position, size * 0.7f, ORANGE);
            // Motion lines
            Vector2 dir = Vector2Normalize(velocity);
            for (int i = 1; i <= 3; i++) {
                Vector2 linePos = Vector2Subtract(position, Vector2Scale(dir, size * i * 0.8f));
                DrawCircleV(linePos, size * 0.3f, Fade(ORANGE, 0.3f / i));
            }
            // Eyes (angry)
            DrawText(">", (int)position.x - 12, (int)position.y - 8, 20, RED);
            DrawText("<", (int)position.x - 2, (int)position.y - 8, 20, RED);
            break;
        }
            
        case ENEMY_TANK: {
            // Tank: Large with armor plating
            DrawCircleV(position, size, color);
            DrawCircleV(position, size * 0.8f, DARKGRAY);
            // Armor segments
            for (int i = 0; i < 4; i++) {
                float angle = i * PI / 2.0f;
                Vector2 armorPos = {position.x + cosf(angle) * size * 0.6f, 
                                   position.y + sinf(angle) * size * 0.6f};
                DrawCircleV(armorPos, size * 0.25f, GRAY);
            }
            // Eyes (steady)
            Vector2 eye1 = {position.x - size * 0.25f, position.y - size * 0.15f};
            Vector2 eye2 = {position.x + size * 0.25f, position.y - size * 0.15f};
            DrawCircleV(eye1, size * 0.15f, DARKBLUE);
            DrawCircleV(eye2, size * 0.15f, DARKBLUE);
            break;
        }
            
        case ENEMY_SHOOTER: {
            // Shooter: Purple with gun barrel
            DrawCircleV(position, size, color);
            DrawCircleV(position, size * 0.6f, VIOLET);
            // Gun barrel pointing forward
            Vector2 barrelEnd = {position.x + size * 1.2f, position.y};
            DrawLineEx(position, barrelEnd, size * 0.3f, DARKPURPLE);
            DrawCircleV(barrelEnd, size * 0.2f, PURPLE);
            // Targeting reticle
            DrawCircleLinesV(position, size * 1.5f, Fade(RED, 0.3f));
            break;
        }
            
        case ENEMY_SPLITTER: {
            // Splitter: Pink with split pattern
            DrawCircleV(position, size, color);
            DrawCircleV(position, size * 0.7f, MAGENTA);
            // Split line through middle
            DrawLineEx({position.x - size, position.y}, 
                      {position.x + size, position.y}, 2.0f, DARKPURPLE);
            DrawLineEx({position.x, position.y - size}, 
                      {position.x, position.y + size}, 2.0f, DARKPURPLE);
            // Eyes
            Vector2 eye1s = {position.x - size * 0.3f, position.y - size * 0.2f};
            Vector2 eye2s = {position.x + size * 0.3f, position.y - size * 0.2f};
            DrawCircleV(eye1s, size * 0.15f, WHITE);
            DrawCircleV(eye2s, size * 0.15f, WHITE);
            break;
        }
            
        case ENEMY_HEALER: {
            // Healer: Green with medical cross
            DrawCircleV(position, size, color);
            DrawCircleV(position, size * 0.7f, LIME);
            // Red cross symbol
            float crossSize = size * 0.5f;
            DrawRectangle((int)(position.x - crossSize * 0.2f), 
                         (int)(position.y - crossSize), 
                         (int)(crossSize * 0.4f), (int)(crossSize * 2.0f), WHITE);
            DrawRectangle((int)(position.x - crossSize), 
                         (int)(position.y - crossSize * 0.2f), 
                         (int)(crossSize * 2.0f), (int)(crossSize * 0.4f), WHITE);
            // Healing pulse
            if (healTimer > 2.5f) {
                float pulseAlpha = (healTimer - 2.5f) / 0.5f;  // 0.5s pulse
                DrawCircleLinesV(position, size * (1.0f + pulseAlpha), Fade(GREEN, 1.0f - pulseAlpha));
            }
            break;
        }
            
        case ENEMY_TELEPORTER: {
            // Teleporter: Violet with energy effect
            DrawCircleV(position, size, color);
            DrawCircleV(position, size * 0.6f, PURPLE);
            // Energy particles
            for (int i = 0; i < 6; i++) {
                float angle = (GetTime() * 2.0f + i * PI / 3.0f);
                Vector2 particlePos = {
                    position.x + cosf(angle) * size * 0.8f,
                    position.y + sinf(angle) * size * 0.8f
                };
                DrawCircleV(particlePos, size * 0.15f, Fade(SKYBLUE, 0.7f));
            }
            // Warning flash before teleport
            if (teleportTimer > 2.5f) {
                float flashAlpha = sinf((teleportTimer - 2.5f) * 20.0f);
                DrawCircleLinesV(position, size * 1.5f, Fade(YELLOW, flashAlpha * 0.5f + 0.5f));
            }
            break;
        }
            
        case ENEMY_NORMAL:
        default: {
            // Normal: Standard circle with eyes
            DrawCircleV(position, size, color);
            DrawCircleV(position, size * 0.5f, DARKGRAY);
            // Eyes
            Vector2 eye1n = {position.x - size * 0.3f, position.y - size * 0.2f};
            Vector2 eye2n = {position.x + size * 0.3f, position.y - size * 0.2f};
            DrawCircleV(eye1n, size * 0.2f, BLACK);
            DrawCircleV(eye2n, size * 0.2f, BLACK);
            break;
        }
    }
    
    // Draw health bar above enemy
    float healthBarWidth = size * 2.0f;
    float healthBarHeight = 4.0f;
    float healthPercent = health / maxHealth;
    
    Vector2 barPos = {position.x - healthBarWidth / 2, position.y - size - 10};
    DrawRectangle((int)barPos.x, (int)barPos.y, (int)healthBarWidth, (int)healthBarHeight, DARKGRAY);
    DrawRectangle((int)barPos.x, (int)barPos.y, (int)(healthBarWidth * healthPercent), (int)healthBarHeight, 
                 healthPercent > 0.5f ? GREEN : (healthPercent > 0.25f ? ORANGE : RED));
}

bool Enemy::CollidesWith(Vector2 point, float radius) {
    if (!spawned) return false; // Can't collide during warning phase
    return CheckCollisionCircles(position, size, point, radius);
}
