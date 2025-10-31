#include "Boss.h"
#include <cmath>

void Boss::Init(BossType bossType, Vector2 playerPos) {
    type = bossType;
    phase = PHASE_1;
    active = true;
    defeated = false;
    animTimer = 0.0f;
    flashTimer = 0.0f;
    minionsSpawned = 0;
    
    // Spawn away from player
    float spawnDist = 400.0f;
    float angle = GetRandomValue(0, 360) * DEG2RAD;
    position.x = playerPos.x + cosf(angle) * spawnDist;
    position.y = playerPos.y + sinf(angle) * spawnDist;
    
    // Clamp to world bounds
    position.x = fmaxf(BORDER_SIZE + 100, fminf(WORLD_WIDTH - BORDER_SIZE - 100, position.x));
    position.y = fmaxf(BORDER_SIZE + 100, fminf(WORLD_HEIGHT - BORDER_SIZE - 100, position.y));
    
    velocity = {0, 0};
    moveTimer = 0.0f;
    
    // Boss-specific stats (bosses have MUCH higher HP than regular enemies)
    switch(type) {
        case BOSS_CRUSHER:
            // Giant tank boss - slam attacks and shockwaves
            size = 80.0f;
            maxHealth = 3000.0f;  // Boss HP stays high (damage sponge)
            speed = 120.0f;
            damage = 30.0f;  // 30 damage (30% of player HP)
            color = {100, 50, 50, 255};  // Dark red
            attackCooldown = 3.0f;
            specialAttackCooldown = 8.0f;  // Slam attack every 8s
            moveDuration = 2.0f;
            break;
            
        case BOSS_SWARM_LORD:
            // Medium speed, summons minions, shoots spreads
            size = 70.0f;
            maxHealth = 4500.0f;  // Boss HP stays high
            speed = 150.0f;
            damage = 25.0f;  // 25 damage (25% of player HP)
            color = {50, 100, 50, 255};  // Dark green
            attackCooldown = 2.0f;
            specialAttackCooldown = 6.0f;  // Summon minions every 6s
            moveDuration = 3.0f;
            break;
            
        case BOSS_REAPER:
            // Fast teleporter with homing projectiles
            size = 60.0f;
            maxHealth = 6000.0f;  // Final boss - highest HP
            speed = 200.0f;
            damage = 35.0f;  // 35 damage (35% of player HP)
            color = {80, 40, 120, 255};  // Dark purple
            attackCooldown = 1.5f;
            specialAttackCooldown = 5.0f;  // Teleport every 5s
            moveDuration = 1.5f;
            break;
    }
    
    health = maxHealth;
    attackTimer = 0.0f;
    specialAttackTimer = 0.0f;
    
    // Start with random target
    targetPos = position;
}

void Boss::TakeDamage(float dmg) {
    health -= dmg;
    flashTimer = 0.1f;  // Flash on hit
    
    // Check phase transition
    if (health <= maxHealth * 0.5f && phase == PHASE_1) {
        phase = PHASE_2;
        // Phase 2: faster attacks, stronger
        attackCooldown *= 0.6f;
        specialAttackCooldown *= 0.7f;
        speed *= 1.3f;
        damage *= 1.2f;
    }
    
    if (health <= 0) {
        health = 0;
        defeated = true;
        active = false;
    }
}

void Boss::Update(float dt, Vector2 playerPos, std::vector<BossProjectile>& projectiles, std::vector<Enemy>& minions) {
    if (!active) return;
    
    animTimer += dt;
    flashTimer -= dt;
    attackTimer += dt;
    specialAttackTimer += dt;
    moveTimer += dt;
    
    // Movement behavior - move to random positions periodically
    if (moveTimer >= moveDuration) {
        moveTimer = 0.0f;
        // Pick new random target near player
        float angle = GetRandomValue(0, 360) * DEG2RAD;
        float dist = GetRandomValue(150, 350);
        targetPos.x = playerPos.x + cosf(angle) * dist;
        targetPos.y = playerPos.y + sinf(angle) * dist;
        
        // Clamp target
        targetPos.x = fmaxf(BORDER_SIZE + size, fminf(WORLD_WIDTH - BORDER_SIZE - size, targetPos.x));
        targetPos.y = fmaxf(BORDER_SIZE + size, fminf(WORLD_HEIGHT - BORDER_SIZE - size, targetPos.y));
    }
    
    // Move toward target
    Vector2 dir = Vector2Subtract(targetPos, position);
    float dist = Vector2Length(dir);
    if (dist > 10.0f) {
        dir = Vector2Normalize(dir);
        velocity = Vector2Scale(dir, speed);
        position = Vector2Add(position, Vector2Scale(velocity, dt));
    } else {
        velocity = Vector2Scale(velocity, 0.95f);  // Slow down
        position = Vector2Add(position, Vector2Scale(velocity, dt));
    }
    
    // Keep inside borders
    position.x = fmaxf(BORDER_SIZE + size, fminf(WORLD_WIDTH - BORDER_SIZE - size, position.x));
    position.y = fmaxf(BORDER_SIZE + size, fminf(WORLD_HEIGHT - BORDER_SIZE - size, position.y));
    
    // Regular attacks
    if (attackTimer >= attackCooldown) {
        attackTimer = 0.0f;
        
        switch(type) {
            case BOSS_CRUSHER:
                CrusherAttack(playerPos, projectiles);
                break;
            case BOSS_SWARM_LORD:
                SwarmLordAttack(playerPos, projectiles, minions);
                break;
            case BOSS_REAPER:
                ReaperAttack(playerPos, projectiles);
                break;
        }
    }
    
    // Special attacks
    if (specialAttackTimer >= specialAttackCooldown) {
        specialAttackTimer = 0.0f;
        
        switch(type) {
            case BOSS_CRUSHER: {
                // SLAM ATTACK - shockwave in all directions
                for (int i = 0; i < 16; i++) {
                    float angle = (i / 16.0f) * PI * 2.0f;
                    Vector2 dir = {cosf(angle), sinf(angle)};
                    Vector2 vel = Vector2Scale(dir, 300.0f);
                    
                    BossProjectile proj;
                    proj.Init(position, vel, damage * 1.5f, ORANGE);
                    projectiles.push_back(proj);
                }
                break;
            }
            
            case BOSS_SWARM_LORD: {
                // SUMMON MINIONS - spawn 3 enemies
                for (int i = 0; i < 3; i++) {
                    Enemy minion;
                    float angle = (i / 3.0f) * PI * 2.0f;
                    Vector2 spawnPos = {
                        position.x + cosf(angle) * 100.0f,
                        position.y + sinf(angle) * 100.0f
                    };
                    minion.InitWithType(spawnPos, 1, ENEMY_CHARGER);  // Spawn chargers
                    minion.spawned = true;  // Skip spawn animation
                    minions.push_back(minion);
                    minionsSpawned++;
                }
                break;
            }
            
            case BOSS_REAPER: {
                // TELEPORT - appear near player
                float angle = GetRandomValue(0, 360) * DEG2RAD;
                float dist = 200.0f;
                position.x = playerPos.x + cosf(angle) * dist;
                position.y = playerPos.y + sinf(angle) * dist;
                
                // Clamp
                position.x = fmaxf(BORDER_SIZE + size, fminf(WORLD_WIDTH - BORDER_SIZE - size, position.x));
                position.y = fmaxf(BORDER_SIZE + size, fminf(WORLD_HEIGHT - BORDER_SIZE - size, position.y));
                
                // Shoot burst after teleport
                for (int i = 0; i < 8; i++) {
                    float burstAngle = (i / 8.0f) * PI * 2.0f;
                    Vector2 dir = {cosf(burstAngle), sinf(burstAngle)};
                    Vector2 vel = Vector2Scale(dir, 400.0f);
                    
                    BossProjectile proj;
                    proj.Init(position, vel, damage, PURPLE);
                    projectiles.push_back(proj);
                }
                break;
            }
        }
    }
}

void Boss::CrusherAttack(Vector2 playerPos, std::vector<BossProjectile>& projectiles) {
    // Phase 1: Single projectile toward player
    // Phase 2: 3-way spread
    
    Vector2 dir = Vector2Subtract(playerPos, position);
    if (Vector2Length(dir) > 0) {
        dir = Vector2Normalize(dir);
        
        if (phase == PHASE_1) {
            // Single shot
            Vector2 vel = Vector2Scale(dir, 250.0f);
            BossProjectile proj;
            proj.Init(position, vel, damage, color);
            projectiles.push_back(proj);
        } else {
            // 3-way spread
            for (int i = -1; i <= 1; i++) {
                float angleOffset = i * 0.3f;  // 30 degree spread
                float angle = atan2f(dir.y, dir.x) + angleOffset;
                Vector2 spreadDir = {cosf(angle), sinf(angle)};
                Vector2 vel = Vector2Scale(spreadDir, 280.0f);
                
                BossProjectile proj;
                proj.Init(position, vel, damage, color);
                projectiles.push_back(proj);
            }
        }
    }
}

void Boss::SwarmLordAttack(Vector2 playerPos, std::vector<BossProjectile>& projectiles, std::vector<Enemy>& minions) {
    // Phase 1: 5-way spread
    // Phase 2: 8-way spread + random
    
    int shots = (phase == PHASE_1) ? 5 : 8;
    
    for (int i = 0; i < shots; i++) {
        float angle = (i / (float)shots) * PI * 2.0f + animTimer;  // Rotating pattern
        Vector2 dir = {cosf(angle), sinf(angle)};
        Vector2 vel = Vector2Scale(dir, 220.0f);
        
        BossProjectile proj;
        proj.Init(position, vel, damage * 0.8f, color);
        projectiles.push_back(proj);
    }
}

void Boss::ReaperAttack(Vector2 playerPos, std::vector<BossProjectile>& projectiles) {
    // Phase 1: Aimed shot toward player
    // Phase 2: Aimed shot + 2 homing shots
    
    Vector2 dir = Vector2Subtract(playerPos, position);
    if (Vector2Length(dir) > 0) {
        dir = Vector2Normalize(dir);
        
        // Aimed shot
        Vector2 vel = Vector2Scale(dir, 350.0f);
        BossProjectile proj;
        proj.Init(position, vel, damage, color);
        projectiles.push_back(proj);
        
        if (phase == PHASE_2) {
            // Add 2 side shots
            for (int i = -1; i <= 1; i += 2) {
                float angleOffset = i * 0.5f;
                float angle = atan2f(dir.y, dir.x) + angleOffset;
                Vector2 sideDir = {cosf(angle), sinf(angle)};
                Vector2 sideVel = Vector2Scale(sideDir, 320.0f);
                
                BossProjectile sideProj;
                sideProj.Init(position, sideVel, damage * 0.9f, DARKPURPLE);
                projectiles.push_back(sideProj);
            }
        }
    }
}

void Boss::Draw() {
    if (!active && !defeated) return;
    
    // Defeated boss fades out
    float alpha = defeated ? 0.3f : 1.0f;
    
    // Damage flash
    Color drawColor = color;
    if (flashTimer > 0) {
        drawColor = WHITE;
    }
    
    // Phase 2 glow
    if (phase == PHASE_2) {
        DrawCircleV(position, size * 1.3f, Fade(RED, 0.4f * alpha));
    }
    
    // Boss body
    DrawCircleV(position, size, Fade(drawColor, alpha));
    DrawCircleV(position, size * 0.8f, Fade(BLACK, 0.6f * alpha));
    
    // Boss-specific visuals
    switch(type) {
        case BOSS_CRUSHER:
            // Spikes
            for (int i = 0; i < 8; i++) {
                float angle = (i / 8.0f) * PI * 2.0f + animTimer;
                Vector2 spikeEnd = {
                    position.x + cosf(angle) * size,
                    position.y + sinf(angle) * size
                };
                DrawLineEx(position, spikeEnd, 6, Fade(DARKGRAY, alpha));
            }
            break;
            
        case BOSS_SWARM_LORD:
            // Rotating segments
            for (int i = 0; i < 6; i++) {
                float angle = (i / 6.0f) * PI * 2.0f + animTimer * 2.0f;
                Vector2 segmentPos = {
                    position.x + cosf(angle) * size * 0.6f,
                    position.y + sinf(angle) * size * 0.6f
                };
                DrawCircleV(segmentPos, 12, Fade(GREEN, alpha));
            }
            break;
            
        case BOSS_REAPER:
            // Scythe blade
            float scytheAngle = animTimer * 3.0f;
            Vector2 scytheStart = {
                position.x + cosf(scytheAngle) * size * 0.3f,
                position.y + sinf(scytheAngle) * size * 0.3f
            };
            Vector2 scytheEnd = {
                position.x + cosf(scytheAngle) * size * 1.2f,
                position.y + sinf(scytheAngle) * size * 1.2f
            };
            DrawLineEx(scytheStart, scytheEnd, 8, Fade(PURPLE, alpha));
            DrawCircleV(scytheEnd, 15, Fade(DARKPURPLE, alpha));
            break;
    }
    
    // Eyes
    if (!defeated) {
        Vector2 leftEye = {position.x - size * 0.3f, position.y - size * 0.2f};
        Vector2 rightEye = {position.x + size * 0.3f, position.y - size * 0.2f};
        
        Color eyeColor = (phase == PHASE_2) ? RED : YELLOW;
        DrawCircleV(leftEye, 8, eyeColor);
        DrawCircleV(rightEye, 8, eyeColor);
        DrawCircleV(leftEye, 4, BLACK);
        DrawCircleV(rightEye, 4, BLACK);
    }
    
    // Health bar
    float barWidth = 200.0f;
    float barHeight = 15.0f;
    Vector2 barPos = {position.x - barWidth / 2, position.y - size - 30};
    
    // Background
    DrawRectangle((int)barPos.x - 2, (int)barPos.y - 2, (int)barWidth + 4, (int)barHeight + 4, BLACK);
    DrawRectangle((int)barPos.x, (int)barPos.y, (int)barWidth, (int)barHeight, DARKGRAY);
    
    // Health fill
    float healthPercent = health / maxHealth;
    Color healthColor = (healthPercent > 0.5f) ? GREEN : (healthPercent > 0.25f) ? YELLOW : RED;
    DrawRectangle((int)barPos.x, (int)barPos.y, (int)(barWidth * healthPercent), (int)barHeight, healthColor);
    
    // Phase indicator
    if (phase == PHASE_2) {
        const char* phaseText = "ENRAGED!";
        int textWidth = MeasureText(phaseText, 20);
        DrawText(phaseText, (int)(position.x - textWidth / 2), (int)(barPos.y - 25), 20, RED);
    }
}

bool Boss::CollidesWith(Vector2 point, float radius) {
    return Vector2Distance(position, point) < (size + radius);
}
