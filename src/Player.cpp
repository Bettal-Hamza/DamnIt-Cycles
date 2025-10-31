#include "../include/Player.h"
#include "../include/MetaProgression.h"
#include <cmath>

void Player::Init() {
    // Spawn in center of huge open world
    position = {WORLD_WIDTH / 2.0f, WORLD_HEIGHT / 2.0f};
    angle = 0.0f;
    alive = true;
    health = MAX_HEALTH;
    maxHealth = MAX_HEALTH;
    invulnerableTimer = 0.0f;
    speedUpgrade = 0;
    critChanceBonus = 0;
    pickupRangeBonus = 0;
    extraProjectiles = 0;
    orbitAngle1 = 0.0f;
    orbitAngle2 = 180.0f;  // Start opposite sides
    
    // Dash system
    isDashing = false;
    dashTimer = 0.0f;
    dashCooldown = 3.0f;      // 3 second cooldown
    dashCooldownTimer = 0.0f;  // Start ready
    dashSpeed = 800.0f;        // Fast dash speed
    dashDuration = 0.2f;       // 0.2 second dash
    dashDistance = 160.0f;     // Distance covered (speed * duration)
    dashDirection = {0, 0};
    
    // Thunder magic
    hasThunder = false;
    thunderLevel = 0;
    thunderCooldown = 1.5f;  // 1.5 seconds between strikes
    thunderTimer = 0.0f;
    
    // Tornado magic
    hasTornado = false;
    tornadoLevel = 0;
    tornadoCooldown = 3.0f;  // 3 seconds between tornadoes
    tornadoTimer = 0.0f;
    
    // EXP System
    currentExp = 0;
    playerLevel = 1;
    expToNextLevel = GetExpForLevel(1);
    
    // Coins
    coins = 0;
    
    // Epic abilities (all start disabled)
    hasPiercingShots = false;
    hasBouncingShots = false;
    hasExplosiveShots = false;
    hasHomingShots = false;
    hasChainLightning = false;
    hasSplittingShots = false;
    hasOrbitFire = false;
    hasRapidFire = false;
    bouncingCount = 0;
    chainCount = 0;
    
    // NEW STAT BONUSES
    lifestealPercent = 0.0f;
    armorPercent = 0.0f;
    dodgeChance = 0.0f;
    dashCooldownReduction = 0.0f;
    projectileSizeMultiplier = 1.0f;
    aoeRadiusMultiplier = 1.0f;
    vampirism = 0;
    thornsPercent = 0.0f;
    shieldRegenRate = 0.0f;
    critDamageMultiplier = 2.0f;  // Default 200% crit damage
    coinDropMultiplier = 1.0f;
    xpGainMultiplier = 1.0f;
    invulnerableTimeBonus = 0.0f;
    
    // GOD ABILITY SYSTEM
    // castAbility = CAST_NONE;
    // castCooldown = 5.0f;
    // castCooldownTimer = 0.0f;
    
    // callAbility = CALL_NONE;
    // callCooldown = 12.0f;
    // callCooldownTimer = 0.0f;
    
    // primaryGod = GOD_NONE;
    // secondaryGod = GOD_NONE;
    
    // Sprite animation
    currentFrame = 0;
    frameTimer = 0.0f;
    
    // Start with ONLY pistol (no magic yet)
    hasGun = true;
    hasMagic = false;
    magicLevel = 0;
    gunWeapon.Init(WEAPON_PISTOL);
}

// Calculate EXP needed for a level (LINEAR growth - much fairer!)
int Player::GetExpForLevel(int level) {
    // Formula: 80 + (level * 40) - Linear, predictable progression
    // Level 1: 120 XP
    // Level 2: 160 XP
    // Level 3: 200 XP
    // Level 4: 240 XP
    // Level 5: 280 XP
    // Exponential XP scaling
    return 80 + (level * 40);
}

void Player::AddExp(int exp) {
    currentExp += exp;
}

bool Player::CanLevelUp() {
    return currentExp >= expToNextLevel;
}

void Player::LevelUp() {
    currentExp -= expToNextLevel;
    playerLevel++;
    expToNextLevel = GetExpForLevel(playerLevel);
}

void Player::SetGunWeapon(WeaponType type) {
    hasGun = true;
    gunWeapon.Init(type);
}

void Player::UnlockMagic() {
    hasMagic = true;
    magicLevel = 1;
}

void Player::UpgradeMagic() {
    if (hasMagic && magicLevel < MAX_UPGRADE_LEVEL) {
        magicLevel++;
    }
}

void Player::TakeDamage(float damage) {
    // Invulnerable during dash
    if (invulnerableTimer <= 0.0f && !isDashing) {
        // Dodge chance
        if (dodgeChance > 0.0f) {
            float roll = GetRandomValue(0, 100);
            if (roll < dodgeChance) {
                return; // Dodged
            }
        }
        
        // Apply armor damage reduction
        float armor = g_MetaProgression.GetUpgradeValue(META_ARMOR) / 100.0f;
        armor += armorPercent / 100.0f;  // Add upgrade armor
        armor = fminf(armor, 0.9f);  // Cap at 90% reduction
        float actualDamage = damage * (1.0f - armor);
        
        health -= actualDamage;
        invulnerableTimer = 1.0f + invulnerableTimeBonus; // Base 1s + bonuses
        
        if (health <= 0) {
            health = 0;
            alive = false;
        }
    }
}

void Player::Dash(Vector2 direction) {
    if (CanDash() && Vector2Length(direction) > 0.1f) {
        isDashing = true;
        dashTimer = dashDuration;
        // Apply cooldown reduction
        float actualCooldown = dashCooldown * (1.0f - dashCooldownReduction / 100.0f);
        dashCooldownTimer = actualCooldown;
        dashDirection = Vector2Normalize(direction);
    }
}

bool Player::CanDash() {
    return !isDashing && dashCooldownTimer <= 0.0f;
}

float Player::GetSpeed() {
    return PLAYER_SPEED * (1.0f + speedUpgrade * 0.2f); // 20% faster per upgrade
}

void Player::GetOrbitPositions(Vector2& circle1Pos, Vector2& circle2Pos) {
    const float ORBIT_RADIUS = 60.0f;  // Match the visual radius
    float rad1 = orbitAngle1 * DEG2RAD;
    float rad2 = orbitAngle2 * DEG2RAD;
    
    circle1Pos = {
        position.x + cosf(rad1) * ORBIT_RADIUS,
        position.y + sinf(rad1) * ORBIT_RADIUS
    };
    
    circle2Pos = {
        position.x + cosf(rad2) * ORBIT_RADIUS,
        position.y + sinf(rad2) * ORBIT_RADIUS
    };
}

void Player::Update(float dt) {
    // Update invulnerability timer
    if (invulnerableTimer > 0.0f) {
        invulnerableTimer -= dt;
    }
    
    // Update dash cooldown
    if (dashCooldownTimer > 0.0f) {
        dashCooldownTimer -= dt;
    }
    
    // Update ability cooldowns - DISABLED
    // if (castCooldownTimer > 0.0f) {
    //     castCooldownTimer -= dt;
    // }
    // if (callCooldownTimer > 0.0f) {
    //     callCooldownTimer -= dt;
    // }
    
    // Update dash state
    if (isDashing) {
        dashTimer -= dt;
        
        if (dashTimer <= 0.0f) {
            // Dash finished
            isDashing = false;
            dashTimer = 0.0f;
        } else {
            // Move at high speed during dash
            Vector2 dashMovement = Vector2Scale(dashDirection, dashSpeed * dt);
            position = Vector2Add(position, dashMovement);
            
            // Keep player inside huge world borders
            float minX = BORDER_SIZE + PLAYER_SIZE;
            float maxX = WORLD_WIDTH - BORDER_SIZE - PLAYER_SIZE;
            float minY = BORDER_SIZE + PLAYER_SIZE;
            float maxY = WORLD_HEIGHT - BORDER_SIZE - PLAYER_SIZE;
            
            if (position.x < minX) position.x = minX;
            if (position.x > maxX) position.x = maxX;
            if (position.y < minY) position.y = minY;
            if (position.y > maxY) position.y = maxY;
        }
    }
    
    // Health regeneration from meta-upgrade + shield regen upgrade
    if (alive) {
        float regen = g_MetaProgression.GetUpgradeValue(META_REGEN);
        regen += shieldRegenRate;  // Add upgrade regen
        health = fminf(health + regen * dt, maxHealth);
    }
    
    // Update orbit angles for spinning weapon circles
    orbitAngle1 += 180.0f * dt;  // 180 degrees per second
    orbitAngle2 += 180.0f * dt;
    if (orbitAngle1 >= 360.0f) orbitAngle1 -= 360.0f;
    if (orbitAngle2 >= 360.0f) orbitAngle2 -= 360.0f;
    
    // Update sprite animation
    frameTimer += dt;
    if (frameTimer >= FRAME_SPEED) {
        frameTimer = 0.0f;
        currentFrame = (currentFrame + 1) % FRAME_COUNT;  // Cycle through 5 frames
    }
    
    // Normal movement (only if not dashing)
    if (!isDashing) {
        Vector2 movement = {0, 0};
        
        if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) movement.y -= 1;
        if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) movement.y += 1;
        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) movement.x -= 1;
        if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) movement.x += 1;
        
        // Normalize diagonal movement
        if (movement.x != 0 || movement.y != 0) {
            movement = Vector2Normalize(movement);
            movement = Vector2Scale(movement, GetSpeed() * dt);
            position = Vector2Add(position, movement);
            
            // Keep player inside huge world borders
            float minX = BORDER_SIZE + PLAYER_SIZE;
            float maxX = WORLD_WIDTH - BORDER_SIZE - PLAYER_SIZE;
            float minY = BORDER_SIZE + PLAYER_SIZE;
            float maxY = WORLD_HEIGHT - BORDER_SIZE - PLAYER_SIZE;
            
            if (position.x < minX) position.x = minX;
            if (position.x > maxX) position.x = maxX;
            if (position.y < minY) position.y = minY;
            if (position.y > maxY) position.y = maxY;
        }
    }
}

void Player::Draw() {
    // Flash when invulnerable
    if (invulnerableTimer > 0.0f && ((int)(invulnerableTimer * 10) % 2 == 0)) {
        return; // Skip drawing for flashing effect
    }
    
    // Draw orbiting magic circles (if magic unlocked)
    if (hasMagic) {
        const float ORBIT_RADIUS = 60.0f;
        const float CIRCLE_SIZE = 15.0f;
        
        // Calculate positions
        float rad1 = orbitAngle1 * DEG2RAD;
        float rad2 = orbitAngle2 * DEG2RAD;
        
        Vector2 circle1Pos = {
            position.x + cosf(rad1) * ORBIT_RADIUS,
            position.y + sinf(rad1) * ORBIT_RADIUS
        };
        
        Vector2 circle2Pos = {
            position.x + cosf(rad2) * ORBIT_RADIUS,
            position.y + sinf(rad2) * ORBIT_RADIUS
        };
        
        Color magicColor = PURPLE;
        
        // Draw orbiting circles with trail effect
        // Circle 1
        for (int i = 0; i < 3; i++) {
            float trailAngle = rad1 - (i * 15.0f * DEG2RAD);
            Vector2 trailPos = {
                position.x + cosf(trailAngle) * ORBIT_RADIUS,
                position.y + sinf(trailAngle) * ORBIT_RADIUS
            };
            float alpha = 0.4f - i * 0.15f;
            float size = CIRCLE_SIZE * (1.0f - i * 0.2f);
            DrawCircleV(trailPos, size, Fade(magicColor, alpha));
        }
        
        DrawCircleV(circle1Pos, CIRCLE_SIZE, magicColor);
        DrawCircleV(circle1Pos, CIRCLE_SIZE * 0.7f, Fade(WHITE, 0.8f));
        DrawCircleV(circle1Pos, CIRCLE_SIZE * 0.4f, magicColor);
        
        // Spinning star inside
        float starRot1 = orbitAngle1 * 3.0f * DEG2RAD;
        for (int i = 0; i < 4; i++) {
            float angle = starRot1 + i * PI / 2.0f;
            Vector2 starPoint = {
                circle1Pos.x + cosf(angle) * CIRCLE_SIZE * 0.5f,
                circle1Pos.y + sinf(angle) * CIRCLE_SIZE * 0.5f
            };
            DrawLineEx(circle1Pos, starPoint, 2.0f, WHITE);
        }
        
        // Circle 2
        for (int i = 0; i < 3; i++) {
            float trailAngle = rad2 - (i * 15.0f * DEG2RAD);
            Vector2 trailPos = {
                position.x + cosf(trailAngle) * ORBIT_RADIUS,
                position.y + sinf(trailAngle) * ORBIT_RADIUS
            };
            float alpha = 0.4f - i * 0.15f;
            float size = CIRCLE_SIZE * (1.0f - i * 0.2f);
            DrawCircleV(trailPos, size, Fade(magicColor, alpha));
        }
        
        DrawCircleV(circle2Pos, CIRCLE_SIZE, magicColor);
        DrawCircleV(circle2Pos, CIRCLE_SIZE * 0.7f, Fade(WHITE, 0.8f));
        DrawCircleV(circle2Pos, CIRCLE_SIZE * 0.4f, magicColor);
        
        // Spinning star inside
        float starRot2 = orbitAngle2 * 3.0f * DEG2RAD;
        for (int i = 0; i < 4; i++) {
            float angle = starRot2 + i * PI / 2.0f;
            Vector2 starPoint = {
                circle2Pos.x + cosf(angle) * CIRCLE_SIZE * 0.5f,
                circle2Pos.y + sinf(angle) * CIRCLE_SIZE * 0.5f
            };
            DrawLineEx(circle2Pos, starPoint, 2.0f, WHITE);
        }
    }
    
    //
    float time = GetTime();
    
    // Flash when invulnerable
    bool flashing = invulnerableTimer > 0.0f && ((int)(time * 15.0f) % 2 == 0);
    
    // Player size
    float size = PLAYER_SIZE * 1.2f;
    
    // Dash trail effect - leave afterimages
    if (isDashing) {
        // Draw multiple faded copies behind player
        for (int i = 1; i <= 5; i++) {
            float trailProgress = i * 0.15f;  // 0.15, 0.30, 0.45, 0.60, 0.75
            Vector2 trailPos = Vector2Subtract(position, Vector2Scale(dashDirection, dashSpeed * dashTimer * trailProgress));
            float alpha = 0.5f - (i * 0.1f);  // Fade out
            float trailSize = size * (1.0f - i * 0.1f);  // Shrink
            
            // Draw trail copy
            DrawRectangle(trailPos.x - trailSize, trailPos.y - trailSize, 
                         trailSize * 2, trailSize * 2, Fade(SKYBLUE, alpha));
        }
    }
    
    // Simple pixel color styles
    Color bodyColor;
    int style = playerLevel % 4;
    
    if (style == 0) bodyColor = flashing ? SKYBLUE : Color{255, 100, 100, 255};  // Red
    else if (style == 1) bodyColor = flashing ? SKYBLUE : Color{100, 150, 255, 255};  // Blue
    else if (style == 2) bodyColor = flashing ? SKYBLUE : Color{100, 255, 150, 255};  // Green
    else bodyColor = flashing ? SKYBLUE : Color{255, 200, 100, 255};  // Yellow
    
    // Simple square body
    DrawRectangle(position.x - size, position.y - size, size * 2, size * 2, bodyColor);
    
    // Two black pixel eyes (just 2x2 pixels each)
    float eyeY = position.y - size * 0.3f;
    DrawRectangle(position.x - size * 0.4f, eyeY, 5, 5, BLACK);  // Left eye
    DrawRectangle(position.x + size * 0.4f - 2, eyeY, 5, 5, BLACK);  // Right eye
}

void Player::DrawDashCooldown() {
    // Only draw if dash is on cooldown
    if (dashCooldownTimer > 0.0f) {
        float barWidth = 40.0f;
        float barHeight = 4.0f;
        float barY = position.y + PLAYER_SIZE * 2.0f + 5.0f;  // Below player
        float barX = position.x - barWidth / 2.0f;
        
        // Progress (0 = on cooldown, 1 = ready)
        float progress = 1.0f - (dashCooldownTimer / dashCooldown);
        
        // Background (dark)
        DrawRectangle(barX, barY, barWidth, barHeight, Fade(BLACK, 0.6f));
        
        // Cooldown bar (cyan filling up)
        DrawRectangle(barX, barY, barWidth * progress, barHeight, SKYBLUE);
        
        // Border
        DrawRectangleLines(barX, barY, barWidth, barHeight, WHITE);
    }
}

//

#if 0
void Player::UseCast() {
    if (CanUseCast()) {
        castCooldownTimer = castCooldown;
        // Actual cast effect will be handled in GameUpdate.cpp
    }
}

void Player::UseCall() {
    if (CanUseCall()) {
        callCooldownTimer = callCooldown;
        // Actual call effect will be handled in GameUpdate.cpp
    }
}

bool Player::CanUseCast() {
    return castAbility != CAST_NONE && castCooldownTimer <= 0.0f;
}

bool Player::CanUseCall() {
    return callAbility != CALL_NONE && callCooldownTimer <= 0.0f;
}
#endif  // End disabled god abilities

#if 0
void Player::DrawAbilityCooldowns() {
    // DISABLED - No god abilities active for testing
    return; // Early return to skip all the ability drawing code
    
    #if 0
    float barWidth = 50.0f;
    float barHeight = 6.0f;
    float barSpacing = 10.0f;
    float barY = position.y + PLAYER_SIZE * 2.0f + 20.0f;  // Below dash cooldown
    
    // Cast Ability (J Key) - Green
    if (castAbility != CAST_NONE) {
        float barX = position.x - barWidth - barSpacing / 2;
        float progress = 1.0f - (castCooldownTimer / castCooldown);
        
        // Background
        DrawRectangle(barX, barY, barWidth, barHeight, Fade(BLACK, 0.6f));
        
        // Progress bar
        Color barColor = castCooldownTimer > 0 ? DARKGREEN : LIME;
        DrawRectangle(barX, barY, barWidth * progress, barHeight, barColor);
        
        // Border
        DrawRectangleLines(barX, barY, barWidth, barHeight, WHITE);
        
        // "J" label
        DrawText("J", barX - 12, barY - 2, 10, WHITE);
    }
    
    // Call Ability (K Key) - Red
    if (callAbility != CALL_NONE) {
        float barX = position.x + barSpacing / 2;
        float progress = 1.0f - (callCooldownTimer / callCooldown);
        
        // Background
        DrawRectangle(barX, barY, barWidth, barHeight, Fade(BLACK, 0.6f));
        
        // Progress bar
        Color barColor = callCooldownTimer > 0 ? MAROON : RED;
        DrawRectangle(barX, barY, barWidth * progress, barHeight, barColor);
        
        // Border
        DrawRectangleLines(barX, barY, barWidth, barHeight, WHITE);
        
        // "K" label
        DrawText("K", barX - 12, barY - 2, 10, WHITE);
    }
    #endif
}
#endif  // End entire DrawAbilityCooldowns function
