#include "../include/Game.h"
#include "../include/MetaProgression.h"
#include <algorithm>
#include <cmath>

void Game::Update(float dt) {
    // Update music streams
    if (audioLoaded) {
        UpdateMusicStream(menuMusic);
        UpdateMusicStream(gameplayMusic);
        UpdateMusicStream(bossMusic);
    }
    
    switch (currentState) {
        case STATE_MAIN_MENU:
            UpdateMainMenu(dt);
            break;
        case STATE_UPGRADE_SHOP:
            UpdateUpgradeShop(dt);
            break;
        case STATE_PLAYING:
            UpdatePlaying(dt);
            break;
        case STATE_PAUSED:
            UpdatePaused(dt);
            break;
        case STATE_GAME_OVER:
            UpdateGameOver(dt);
            break;
    }
}

void Game::UpdateMainMenu(float) {
    // Toggle fullscreen with F11
    if (IsKeyPressed(KEY_F11)) {
        ToggleFullscreenMode();
    }
    
    // Start menu music if not playing
    if (audioLoaded && !IsMusicStreamPlaying(menuMusic)) {
        StopMusicStream(gameplayMusic);
        StopMusicStream(bossMusic);
        PlayMusicStream(menuMusic);
    }
    
    // Handle button clicks
    Vector2 mousePos = GetMousePosition();
    
    int buttonWidth = 300;
    int buttonHeight = 60;
    int buttonX = WINDOW_WIDTH / 2 - buttonWidth / 2;
    int startY = WINDOW_HEIGHT / 2 - 100;
    
    // Play button
    if (mousePos.x >= buttonX && mousePos.x <= buttonX + buttonWidth &&
        mousePos.y >= startY && mousePos.y <= startY + buttonHeight) {
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            currentState = STATE_PLAYING;
            StartNewRun();
            
            // Start gameplay music
            if (audioLoaded) {
                StopMusicStream(menuMusic);
                StopMusicStream(bossMusic);
                PlayMusicStream(gameplayMusic);
            }
        }
    }
    
    // Upgrades button (only if unlocked)
    if (g_MetaProgression.hasPlayedOnce) {
        int upgradesY = startY + 80;
        if (mousePos.x >= buttonX && mousePos.x <= buttonX + buttonWidth &&
            mousePos.y >= upgradesY && mousePos.y <= upgradesY + buttonHeight) {
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                currentState = STATE_UPGRADE_SHOP;
            }
        }
    }
    
    // Quit button
    int quitY = startY + 160;
    if (mousePos.x >= buttonX && mousePos.x <= buttonX + buttonWidth &&
        mousePos.y >= quitY && mousePos.y <= quitY + buttonHeight) {
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            CloseWindow();
        }
    }
}

void Game::UpdateUpgradeShop(float) {
    Vector2 mousePos = GetMousePosition();
    hoveredUpgrade = -1;
    
    int upgradeWidth = 350;
    int upgradeHeight = 120;
    int spacing = 20;
    int columns = 3;
    int startX = (WINDOW_WIDTH - (upgradeWidth * columns + spacing * (columns - 1))) / 2;
    int startY = 150;
    
    // Check hover/click on upgrades
    for (int i = 0; i < META_UPGRADE_COUNT; i++) {
        int row = i / columns;
        int col = i % columns;
        int x = startX + col * (upgradeWidth + spacing);
        int y = startY + row * (upgradeHeight + spacing);
        
        if (mousePos.x >= x && mousePos.x <= x + upgradeWidth &&
            mousePos.y >= y && mousePos.y <= y + upgradeHeight) {
            hoveredUpgrade = i;
            
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                g_MetaProgression.PurchaseUpgrade((MetaUpgradeType)i);
            }
        }
    }
    
    // Back button
    int backButtonY = WINDOW_HEIGHT - 100;
    int backButtonWidth = 200;
    int backButtonX = WINDOW_WIDTH / 2 - backButtonWidth / 2;
    if (mousePos.x >= backButtonX && mousePos.x <= backButtonX + backButtonWidth &&
        mousePos.y >= backButtonY && mousePos.y <= backButtonY + 50) {
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            currentState = STATE_MAIN_MENU;
        }
    }
}

void Game::UpdateGameOver(float) {
    if (IsKeyPressed(KEY_R)) {
        currentState = STATE_MAIN_MENU;
    }
}

void Game::UpdatePaused(float) {
    // Toggle fullscreen with F11
    if (IsKeyPressed(KEY_F11)) {
        ToggleFullscreenMode();
    }
    
    // Unpause with ESC or P
    if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_P)) {
        currentState = STATE_PLAYING;
    }
    
    // Or quit to menu with Q
    if (IsKeyPressed(KEY_Q)) {
        currentState = STATE_MAIN_MENU;
    }
}

void Game::UpdatePlaying(float dt) {
    // Check for pause key
    if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_P)) {
        currentState = STATE_PAUSED;
        return;
    }
    
    // Toggle fullscreen with F11
    if (IsKeyPressed(KEY_F11)) {
        ToggleFullscreenMode();
    }
    
    //
    if (IsKeyPressed(KEY_ONE)) {
        // Give Piercing Shots
        player.hasPiercingShots = true;
        TraceLog(LOG_INFO, "CHEAT: Enabled Piercing Shots");
    }
    if (IsKeyPressed(KEY_TWO)) {
        // Give Bouncing Shots
        player.hasBouncingShots = true;
        player.bouncingCount = 3;
        TraceLog(LOG_INFO, "CHEAT: Enabled Bouncing Shots");
    }
    if (IsKeyPressed(KEY_THREE)) {
        // Give Explosive Shots
        player.hasExplosiveShots = true;
        TraceLog(LOG_INFO, "CHEAT: Enabled Explosive Shots");
    }
    if (IsKeyPressed(KEY_FOUR)) {
        // Give Homing Shots
        player.hasHomingShots = true;
        TraceLog(LOG_INFO, "CHEAT: Enabled Homing Shots");
    }
    if (IsKeyPressed(KEY_FIVE)) {
        // Give Chain Lightning
        player.hasChainLightning = true;
        player.chainCount = 3;
        TraceLog(LOG_INFO, "CHEAT: Enabled Chain Lightning");
    }
    if (IsKeyPressed(KEY_SIX)) {
        // Give Splitting Shots
        player.hasSplittingShots = true;
        TraceLog(LOG_INFO, "CHEAT: Enabled Splitting Shots");
    }
    if (IsKeyPressed(KEY_SEVEN)) {
        // Give Orbit Fire
        player.hasOrbitFire = true;
        TraceLog(LOG_INFO, "CHEAT: Enabled Orbit Fire");
    }
    if (IsKeyPressed(KEY_EIGHT)) {
        // Give Rapid Fire
        player.hasRapidFire = true;
        TraceLog(LOG_INFO, "CHEAT: Enabled Rapid Fire");
    }
    if (IsKeyPressed(KEY_L)) {
        // Instant level up
        player.AddExp(player.expToNextLevel);
        TraceLog(LOG_INFO, "CHEAT: Level Up!");
    }
    if (IsKeyPressed(KEY_K)) {
        // Kill all enemies
        for (auto& enemy : enemies) {
            enemy.active = false;
        }
        TraceLog(LOG_INFO, "CHEAT: Killed all enemies");
    }
    if (IsKeyPressed(KEY_H)) {
        // Full heal
        player.health = player.maxHealth;
        TraceLog(LOG_INFO, "CHEAT: Full HP");
    }
    if (IsKeyPressed(KEY_G)) {
        // Give gun weapon
        if (!player.hasGun) {
            player.hasGun = true;
            player.gunWeapon.Init(WEAPON_PISTOL);
            TraceLog(LOG_INFO, "CHEAT: Unlocked Gun");
        }
    }
    if (IsKeyPressed(KEY_T)) {
        // Give thunder weapon
        if (!player.hasThunder) {
            player.hasThunder = true;
            player.thunderLevel = 1;
            TraceLog(LOG_INFO, "CHEAT: Unlocked Thunder");
        }
    }
    if (IsKeyPressed(KEY_B)) {
        // Spawn next boss immediately
        if (currentBoss == nullptr) {
            // Determine which boss to spawn based on which haven't been spawned yet
            if (!bossSpawned[0]) {
                // Spawn Crusher
                bossSpawned[0] = true;
                currentBoss = new Boss();
                currentBoss->Init(BOSS_CRUSHER, player.position);
                enemies.clear();
                
                // Switch to boss music
                if (audioLoaded) {
                    StopMusicStream(gameplayMusic);
                    PlayMusicStream(bossMusic);
                }
                
                TraceLog(LOG_INFO, "CHEAT: Spawned THE CRUSHER (Boss 1)");
            } else if (!bossSpawned[1]) {
                // Spawn Swarm Lord
                bossSpawned[1] = true;
                currentBoss = new Boss();
                currentBoss->Init(BOSS_SWARM_LORD, player.position);
                enemies.clear();
                
                // Switch to boss music
                if (audioLoaded) {
                    StopMusicStream(gameplayMusic);
                    PlayMusicStream(bossMusic);
                }
                
                TraceLog(LOG_INFO, "CHEAT: Spawned SWARM LORD (Boss 2)");
            } else if (!bossSpawned[2]) {
                // Spawn Reaper
                bossSpawned[2] = true;
                currentBoss = new Boss();
                currentBoss->Init(BOSS_REAPER, player.position);
                enemies.clear();
                
                // Switch to boss music
                if (audioLoaded) {
                    StopMusicStream(gameplayMusic);
                    PlayMusicStream(bossMusic);
                }
                
                TraceLog(LOG_INFO, "CHEAT: Spawned THE REAPER (Boss 3)");
            } else {
                // All bosses defeated, respawn Reaper for fun
                currentBoss = new Boss();
                currentBoss->Init(BOSS_REAPER, player.position);
                enemies.clear();
                
                // Switch to boss music
                if (audioLoaded) {
                    StopMusicStream(gameplayMusic);
                    PlayMusicStream(bossMusic);
                }
                
                TraceLog(LOG_INFO, "CHEAT: Respawned THE REAPER");
            }
        } else {
            TraceLog(LOG_WARNING, "CHEAT: Boss already active!");
        }
    }
    //
    
    if (gameOver) {
        currentState = STATE_GAME_OVER;
        // Save run stats and souls
        g_MetaProgression.OnRunComplete(player.playerLevel, enemiesKilled);
        g_MetaProgression.AddSouls(soulsThisRun);
        return;
    }
    
    // Update screen shake
    if (screenShake > 0.0f) {
        screenShake -= shakeDecay * dt;
        if (screenShake < 0.0f) screenShake = 0.0f;
    }
    
    // Update camera to follow player smoothly
    worldCamera.target = player.position;
    
    // Keep camera within world bounds (don't show outside the world)
    float halfScreenW = WINDOW_WIDTH / 2.0f;
    float halfScreenH = WINDOW_HEIGHT / 2.0f;
    
    if (worldCamera.target.x - halfScreenW < 0) 
        worldCamera.target.x = halfScreenW;
    if (worldCamera.target.x + halfScreenW > WORLD_WIDTH)
        worldCamera.target.x = WORLD_WIDTH - halfScreenW;
    if (worldCamera.target.y - halfScreenH < 0)
        worldCamera.target.y = halfScreenH;
    if (worldCamera.target.y + halfScreenH > WORLD_HEIGHT)
        worldCamera.target.y = WORLD_HEIGHT - halfScreenH;
    
    // Update DPS calculation
    dpsWindow += dt;
    if (dpsWindow >= 1.0f) {
        currentDPS = totalDamageDealt / dpsWindow;
        totalDamageDealt = 0.0f;
        dpsWindow = 0.0f;
    }
    
    // Handle upgrade card selection FIRST (freeze gameplay)
    if (showingUpgradeCards) {
        Vector2 mousePos = GetMousePosition();
        hoveredCard = -1;
        
        // Check which card is hovered
        for (int i = 0; i < 3; i++) {
            int cardWidth = 200;
            int cardHeight = 280;
            int spacing = 30;
            int totalWidth = cardWidth * 3 + spacing * 2;
            int startX = (WINDOW_WIDTH - totalWidth) / 2;
            int cardX = startX + i * (cardWidth + spacing);
            int cardY = WINDOW_HEIGHT / 2 - cardHeight / 2 + 20;
            
            if (mousePos.x >= cardX && mousePos.x <= cardX + cardWidth &&
                mousePos.y >= cardY && mousePos.y <= cardY + cardHeight) {
                hoveredCard = i;
                
                // Select card on click
                if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                    float oldHealth = player.health;
                    float oldMaxHealth = player.maxHealth;
                    
                    upgradeCards[i].Apply(&player);
                    
                    // Check if health/max health increased from card
                    float healthGain = player.health - oldHealth;
                    if (healthGain > 0 || player.maxHealth > oldMaxHealth) {
                        DamageNumber dmgNum;
                        dmgNum.Init(player.position, healthGain, GREEN, true);
                        damageNumbers.push_back(dmgNum);
                    }
                    
                    // Level up the player
                    player.LevelUp();
                    showingUpgradeCards = false;
                    hoveredCard = -1;
                    
                    // Increase difficulty: spawn faster based on player level (more aggressive)
                    spawnInterval = fmaxf(0.15f, 0.8f - (player.playerLevel * 0.08f));
                    
                    // Restore 30% of max health on level up
                    oldHealth = player.health;
                    player.health = fminf(player.health + player.maxHealth * 0.3f, player.maxHealth);
                    float healAmount = player.health - oldHealth;
                    
                    // Show heal number (add to previous if exists)
                    if (healAmount > 0) {
                        if (healthGain > 0) {
                            // Update the last damage number to include level up heal
                            damageNumbers.back().value += healAmount;
                        } else {
                            DamageNumber dmgNum;
                            dmgNum.Init(player.position, healAmount, GREEN, true);
                            damageNumbers.push_back(dmgNum);
                        }
                    }
                }
            }
        }
        return; // Don't update game during card selection - FREEZE EVERYTHING
    }
    
    // Only update player when NOT showing cards
    player.Update(dt);
    
    // Pre-calculate closest enemy for auto-aim and abilities
    float closestDist = 999999.0f;
    Enemy* closestEnemy = nullptr;
    
    for (auto& enemy : enemies) {
        if (enemy.active && enemy.spawned) {
            float dist = Vector2Distance(player.position, enemy.position);
            if (dist < closestDist) {
                closestDist = dist;
                closestEnemy = &enemy;
            }
        }
    }
    
    // Dash with SPACE key (in direction of movement)
    if (IsKeyPressed(KEY_SPACE) && player.CanDash()) {
        Vector2 dashDir = {0, 0};
        
        // Get movement direction from WASD
        if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) dashDir.y -= 1;
        if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) dashDir.y += 1;
        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) dashDir.x -= 1;
        if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) dashDir.x += 1;
        
        // If no movement keys, dash toward mouse/closest enemy
        if (dashDir.x == 0 && dashDir.y == 0) {
            // Dash toward closest enemy if exists
            for (auto& enemy : enemies) {
                if (enemy.active && enemy.spawned) {
                    dashDir = Vector2Subtract(enemy.position, player.position);
                    break;
                }
            }
            
            // If still no direction, dash forward (right)
            if (dashDir.x == 0 && dashDir.y == 0) {
                dashDir.x = 1;
            }
        }
        
        player.Dash(dashDir);
    }
    
    // Cast/Call abilities with J/K keys
    #if 0
    if (IsKeyPressed(KEY_J) && player.CanUseCast()) {
        player.UseCast();
        
        // ACTIVATION FEEDBACK
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(SKYBLUE, 0.3f));
        AddScreenShake(2.0f);
        
        // Spawn ability based on type
        switch (player.castAbility) {
            case CAST_ZEUS_BOLT: {
                // Fire lightning bolt toward closest enemy or mouse direction
                Vector2 direction = {1, 0};  // Default right
                if (closestEnemy != nullptr) {
                    direction = Vector2Subtract(closestEnemy->position, player.position);
                }
                
                ZeusBolt bolt;
                bolt.Init(player.position, direction, 12.0f, 3);  // 12 damage × 3 chains = 36 total
                zeusBolts.push_back(bolt);
                break;
            }
            case CAST_BLADE_RIFT: {
                // Spawn at mouse position or player position
                BladeRift rift;
                rift.Init(player.position, 6.0f);  // 6 dmg/sec × 4sec = 24 total
                bladeRifts.push_back(rift);
                break;
            }
            case CAST_SEEKING_ARROW: {
                // Find closest enemy index
                int targetIdx = -1;
                for (size_t i = 0; i < enemies.size(); i++) {
                    if (enemies[i].active && enemies[i].spawned) {
                        targetIdx = i;
                        break;
                    }
                }
                
                if (targetIdx >= 0) {
                    SeekingArrow arrow;
                    arrow.Init(player.position, 20.0f, targetIdx);  // 20 damage, guaranteed crit
                    seekingArrows.push_back(arrow);
                }
                break;
            }
            case CAST_FROST_BLAST: {
                // Spawn ice explosion at mouse position or in front of player
                Vector2 spawnPos = player.position;
                if (closestEnemy != nullptr) {
                    Vector2 toEnemy = Vector2Subtract(closestEnemy->position, player.position);
                    float dist = fminf(Vector2Length(toEnemy), 100.0f);
                    spawnPos = Vector2Add(player.position, Vector2Scale(Vector2Normalize(toEnemy), dist));
                }
                
                FrostBlast frost;
                frost.Init(spawnPos, 10.0f, 50.0f, 4.0f);  // 10 dmg, 50% slow, 4s duration
                frostBlasts.push_back(frost);
                break;
            }
            default:
                break;
        }
    }
    
    // Call ability with K key
    if (IsKeyPressed(KEY_K) && player.CanUseCall()) {
        player.UseCall();
        
        // ACTIVATION FEEDBACK
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(GOLD, 0.4f));
        AddScreenShake(5.0f);
        
        // Spawn call effect based on type
        switch (player.callAbility) {
            case CALL_HEAVENS_WRATH: {
                // Strike 5 random enemies with lightning
                std::vector<int> targetIndices;
                for (size_t i = 0; i < enemies.size() && targetIndices.size() < 5; i++) {
                    if (enemies[i].active && enemies[i].spawned) {
                        targetIndices.push_back(i);
                        
                        // Create lightning effect (reuse existing thunder system)
                        Lightning strike;
                        strike.Init(enemies[i].position, 25.0f, i);  // 25 dmg × 5 = 125 total
                        lightnings.push_back(strike);
                    }
                }
                break;
            }
            case CALL_DOOM_STRIKE: {
                // Mark all nearby enemies with doom (not implemented yet, just deal big damage)
                for (auto& enemy : enemies) {
                    if (enemy.active && enemy.spawned) {
                        float dist = Vector2Distance(player.position, enemy.position);
                        if (dist < 400.0f) {  // 400px radius
                            // Deal delayed damage (40)
                            enemy.TakeDamage(40.0f);
                            
                            DamageNumber dmgNum;
                            dmgNum.Init(enemy.position, 40.0f, RED, false, true);  // Show as crit
                            damageNumbers.push_back(dmgNum);
                        }
                    }
                }
                break;
            }
            case CALL_ARTEMIS_VOLLEY: {
                // Rain 15 arrows on random enemies
                for (int i = 0; i < 15; i++) {
                    for (auto& enemy : enemies) {
                        if (enemy.active && enemy.spawned && GetRandomValue(0, 2) == 0) {
                            // 70% crit chance
                            bool isCrit = GetRandomValue(0, 100) < 70;
                            float damage = isCrit ? 15.0f : 8.0f;  // 8-15 dmg × 15 = 120-225 total
                            
                            enemy.TakeDamage(damage);
                            
                            DamageNumber dmgNum;
                            dmgNum.Init(enemy.position, damage, GREEN, false, isCrit);
                            damageNumbers.push_back(dmgNum);
                            break;
                        }
                    }
                }
                break;
            }
            case CALL_GLACIAL_FIELD: {
                // Freeze all enemies for 3 seconds (not implemented yet, just slow them heavily)
                for (auto& enemy : enemies) {
                    if (enemy.active && enemy.spawned) {
                        // Slow by 90% for 3 seconds (would need status effect system)
                        enemy.speed *= 0.1f;  // Temporary crude slow
                    }
                }
                break;
            }
            default:
                break;
        }
    }
    #endif  // End god abilities
    
    // Auto-aim at closest enemy (already calculated above)
    if (closestEnemy != nullptr) {
        // Aim at closest enemy
        Vector2 direction = Vector2Subtract(closestEnemy->position, player.position);
        player.angle = atan2f(direction.y, direction.x);
    }
    
    // Auto-shoot with gun
    if (closestEnemy != nullptr && player.hasGun) {
        player.gunWeapon.shootTimer += dt;
        float fireRate = player.gunWeapon.GetFireRate();
        
        // Rapid Fire - 50% faster fire rate
        if (player.hasRapidFire) {
            fireRate *= 0.5f;
        }
        
        if (player.gunWeapon.shootTimer >= fireRate) {
            // Shoot bullets based on weapon type
            int bulletCount = player.gunWeapon.bulletCount;
            float spread = player.gunWeapon.spread;
            
            for (int b = 0; b < bulletCount; b++) {
                float angleOffset = 0.0f;
                if (bulletCount > 1) {
                    // Spread bullets evenly
                    angleOffset = spread * ((float)b / (bulletCount - 1) - 0.5f);
                }
                
                Bullet bullet;
                bullet.Init(player.position, player.angle + angleOffset, 0, player.gunWeapon.color);
                
                // Bouncing Shots - give bullets bounce count
                if (player.hasBouncingShots) {
                    bullet.bouncesRemaining = player.bouncingCount;
                }
                
                // Limit max bullets to prevent crash
                if (bullets.size() < 500) {
                    bullets.push_back(bullet);
                }
            }
            
            // Play gun shoot sound
            if (audioLoaded) {
                PlaySound(gunShootSound);
            }
            
            player.gunWeapon.shootTimer = 0.0f;
        }
    }
    
    // Auto-cast Thunder
    if (player.hasThunder && closestEnemy != nullptr && closestEnemy->spawned) {
        player.thunderTimer += dt;
        if (player.thunderTimer >= player.thunderCooldown) {
            player.thunderTimer = 0.0f;
            
            // Cast lightning at closest enemy
            float damage = THUNDER_BASE_DAMAGE + (player.thunderLevel - 1) * 5.0f;
            
            // Critical hit chance (15%)
            bool isCrit = GetRandomValue(1, 100) <= 15;
            if (isCrit) {
                damage *= 2.0f;
                AddScreenShake(2.5f);  // Big shake for thunder crits
            }
            
            int enemyIndex = &(*closestEnemy) - &enemies[0];  // Get enemy index
            Lightning lightning;
            lightning.Init(closestEnemy->position, damage, enemyIndex);
            lightnings.push_back(lightning);
            
            // Play laser sound for thunder
            if (audioLoaded) {
                PlaySound(laserShootSound);
            }
        }
    }
    
    // Auto-cast Tornado
    if (player.hasTornado && closestEnemy != nullptr && closestEnemy->spawned) {
        player.tornadoTimer += dt;
        if (player.tornadoTimer >= player.tornadoCooldown) {
            player.tornadoTimer = 0.0f;
            
            // Cast tornado towards closest enemy
            Tornado tornado;
            tornado.Init(player.position, closestEnemy->position);
            tornado.damage = TORNADO_BASE_DAMAGE + (player.tornadoLevel - 1) * 3.0f;
            
            // Critical hit chance (15%)
            if (GetRandomValue(1, 100) <= 15) {
                tornado.damage *= 2.0f;
            }
            
            tornadoes.push_back(tornado);
        }
    }
    
    // Update bullets
    for (auto& bullet : bullets) {
        if (bullet.active) {
            bullet.Update(dt);
            
            // Homing Shots - gradually turn toward nearest enemy
            if (player.hasHomingShots) {
                // Find nearest enemy
                float closestDist = 999999.0f;
                Enemy* closestEnemy = nullptr;
                for (auto& enemy : enemies) {
                    if (!enemy.active || !enemy.spawned) continue;
                    float dist = Vector2Distance(bullet.position, enemy.position);
                    if (dist < closestDist) {
                        closestDist = dist;
                        closestEnemy = &enemy;
                    }
                }
                
                // Turn bullet toward closest enemy
                if (closestEnemy != nullptr) {
                    Vector2 toEnemy = Vector2Subtract(closestEnemy->position, bullet.position);
                    Vector2 targetDir = Vector2Normalize(toEnemy);
                    Vector2 currentDir = Vector2Normalize(bullet.velocity);
                    
                    // Gradually turn toward target (limit turn rate)
                    float turnSpeed = 5.0f; // Radians per second
                    float maxTurnThisFrame = turnSpeed * dt;
                    
                    // Calculate angle difference
                    float currentAngle = atan2f(currentDir.y, currentDir.x);
                    float targetAngle = atan2f(targetDir.y, targetDir.x);
                    float angleDiff = targetAngle - currentAngle;
                    
                    // Normalize angle to [-PI, PI]
                    while (angleDiff > PI) angleDiff -= 2 * PI;
                    while (angleDiff < -PI) angleDiff += 2 * PI;
                    
                    // Clamp turn to max turn rate
                    if (fabsf(angleDiff) > maxTurnThisFrame) {
                        angleDiff = (angleDiff > 0) ? maxTurnThisFrame : -maxTurnThisFrame;
                    }
                    
                    float newAngle = currentAngle + angleDiff;
                    bullet.velocity = {cosf(newAngle) * BULLET_SPEED, sinf(newAngle) * BULLET_SPEED};
                }
            }
        }
    }
    
    // Update lightning strikes
    for (auto& lightning : lightnings) {
        lightning.Update(dt);
        
        // Apply damage on first frame if not already hit
        if (!lightning.hit && lightning.targetEnemyIndex >= 0 && 
            lightning.targetEnemyIndex < (int)enemies.size()) {
            Enemy& enemy = enemies[lightning.targetEnemyIndex];
            if (enemy.active) {
                float dist = Vector2Distance(lightning.targetPos, enemy.position);
                if (dist < 30.0f) {
                    enemy.TakeDamage(lightning.damage);
                    totalDamageDealt += lightning.damage;  // Track DPS
                    lightning.hit = true;
                    
                    // Show damage number (check if it's a crit based on damage value)
                    bool isCrit = lightning.damage > THUNDER_BASE_DAMAGE * 1.5f;  // More than 1.5x = crit
                    DamageNumber dmgNum;
                    Color dmgColor = isCrit ? GOLD : YELLOW;
                    dmgNum.Init(enemy.position, lightning.damage, dmgColor, isCrit);
                    damageNumbers.push_back(dmgNum);
                    
                    // Chain Lightning - chain to additional enemies
                    if (player.hasChainLightning && player.chainCount > 0) {
                        Vector2 chainStartPos = enemy.position;
                        float chainDamage = lightning.damage * 0.7f; // 70% damage for chains
                        std::vector<int> hitIndices;
                        hitIndices.push_back(lightning.targetEnemyIndex);
                        
                        for (int chain = 0; chain < player.chainCount; chain++) {
                            // Find nearest enemy we haven't chained to yet
                            float closestChainDist = 999999.0f;
                            int closestChainIdx = -1;
                            
                            for (size_t i = 0; i < enemies.size(); i++) {
                                if (!enemies[i].active) continue;
                                
                                // Skip if already hit
                                bool alreadyHit = false;
                                for (int hitIdx : hitIndices) {
                                    if (hitIdx == (int)i) {
                                        alreadyHit = true;
                                        break;
                                    }
                                }
                                if (alreadyHit) continue;
                                
                                float dist = Vector2Distance(chainStartPos, enemies[i].position);
                                if (dist < 300.0f && dist < closestChainDist) { // Max chain range
                                    closestChainDist = dist;
                                    closestChainIdx = i;
                                }
                            }
                            
                            // Chain to the next enemy
                            if (closestChainIdx != -1) {
                                Lightning chainLightning;
                                chainLightning.Init(enemies[closestChainIdx].position, chainDamage, closestChainIdx);
                                lightnings.push_back(chainLightning);
                                
                                hitIndices.push_back(closestChainIdx);
                                chainStartPos = enemies[closestChainIdx].position;
                                chainDamage *= 0.7f; // Further reduce damage for next chain
                            } else {
                                break; // No more enemies to chain to
                            }
                        }
                    }
                    
                    if (!enemy.active) {
                        score += 10;
                        enemiesKilled++;
                        AddScreenShake(2.0f);  // Screen shake on kill
                        SpawnExplosion(enemy.position, YELLOW, 12);  // Explosion particles
                        
                        // Soul drop (5% chance for 1-3 souls)
                        if (GetRandomValue(1, 100) <= 5) {
                            int soulDrop = GetRandomValue(1, 3);
                            soulsThisRun += soulDrop;
                        }
                        
                        // Add coins directly
                        int coinValue = GetRandomValue(2, 5);
                        player.coins += coinValue;
                        
                        // Show coin gain
                        DamageNumber dmgNum;
                        dmgNum.Init(enemy.position, coinValue, {255, 215, 0, 255}, true);
                        damageNumbers.push_back(dmgNum);
                        
                        // Spawn EXP orb (luck increases value)
                        float luckBonus = 1.0f + (g_MetaProgression.GetUpgradeValue(META_LUCK) / 100.0f);
                        ExpOrb orb;
                        orb.Init(enemy.position, enemy.expValue * luckBonus);
                        expOrbs.push_back(orb);
                    }
                }
            }
        }
    }
    
    // Remove expired lightning
    lightnings.erase(
        std::remove_if(lightnings.begin(), lightnings.end(),
            [](const Lightning& l) { return l.IsExpired(); }),
        lightnings.end()
    );
    
    // Update tornadoes
    for (auto& tornado : tornadoes) {
        tornado.Update(dt);
        
        // Check collision with enemies
        if (tornado.damageTimer <= 0.0f) {
            for (auto& enemy : enemies) {
                if (enemy.active && enemy.spawned) {
                    if (tornado.CollidesWith(enemy.position, enemy.size)) {
                        // Apply damage
                        enemy.TakeDamage(tornado.damage);
                        totalDamageDealt += tornado.damage;  // Track DPS
                        tornado.damageTimer = 0.25f;  // Damage every 0.25s
                        
                        // Knockback perpendicular to tornado direction
                        Vector2 pushDir = {-tornado.direction.y, tornado.direction.x};
                        Vector2 knockback = Vector2Scale(pushDir, 150.0f);
                        enemy.velocity = Vector2Add(enemy.velocity, Vector2Scale(knockback, dt));
                        
                        // Show damage number
                        DamageNumber dmgNum;
                        dmgNum.Init(enemy.position, tornado.damage, SKYBLUE, false);
                        damageNumbers.push_back(dmgNum);
                        
                        if (!enemy.active) {
                            score += 10;
                            enemiesKilled++;
                            AddScreenShake(2.0f);  // Screen shake on kill
                            SpawnExplosion(enemy.position, SKYBLUE, 12);  // Tornado kill particles
                            
                            // Soul drop (5% chance for 1-3 souls)
                            if (GetRandomValue(1, 100) <= 5) {
                                int soulDrop = GetRandomValue(1, 3);
                                soulsThisRun += soulDrop;
                            }
                            
                            // Add coins directly
                            int coinValue = GetRandomValue(2, 5);
                            player.coins += coinValue;
                            
                            // Show coin gain
                            DamageNumber dmgNum2;
                            dmgNum2.Init(enemy.position, coinValue, {255, 215, 0, 255}, true);
                            damageNumbers.push_back(dmgNum2);
                            
                            // Spawn EXP orb (luck increases value)
                            float luckBonus = 1.0f + (g_MetaProgression.GetUpgradeValue(META_LUCK) / 100.0f);
                            ExpOrb orb;
                            orb.Init(enemy.position, enemy.expValue * luckBonus);
                            expOrbs.push_back(orb);
                        }
                    }
                }
            }
        }
    }
    
    // Remove expired tornadoes
    tornadoes.erase(
        std::remove_if(tornadoes.begin(), tornadoes.end(),
            [](const Tornado& t) { return t.IsExpired(); }),
        tornadoes.end()
    );
    
    //
    
    // Update Zeus Bolts (chain lightning)
    for (auto& bolt : zeusBolts) {
        if (bolt.active) {
            bolt.Update(dt);
            
            // Check collision with enemies
            for (size_t i = 0; i < enemies.size(); i++) {
                if (!enemies[i].active || !enemies[i].spawned) continue;
                
                // Check if we've already hit this enemy
                bool alreadyHit = false;
                for (int hitIdx : bolt.hitEnemies) {
                    if (hitIdx == (int)i) {
                        alreadyHit = true;
                        break;
                    }
                }
                if (alreadyHit) continue;
                
                float dist = Vector2Distance(bolt.position, enemies[i].position);
                if (dist < 20.0f) {
                    // Hit enemy
                    enemies[i].TakeDamage(bolt.damage);
                    bolt.hitEnemies.push_back(i);
                    
                    DamageNumber dmgNum;
                    dmgNum.Init(enemies[i].position, bolt.damage, YELLOW, false, false);
                    damageNumbers.push_back(dmgNum);
                    
                    // Chain to another enemy if chains remaining
                    if (bolt.chainsRemaining > 0) {
                        bolt.chainsRemaining--;
                        
                        // Find nearest enemy to chain to
                        float closestDist = 999999.0f;
                        int closestIdx = -1;
                        
                        for (size_t j = 0; j < enemies.size(); j++) {
                            if (!enemies[j].active || !enemies[j].spawned) continue;
                            if ((int)j == (int)i) continue;  // Skip current target
                            
                            // Check if already hit
                            bool wasHit = false;
                            for (int hitIdx : bolt.hitEnemies) {
                                if (hitIdx == (int)j) {
                                    wasHit = true;
                                    break;
                                }
                            }
                            if (wasHit) continue;
                            
                            float chainDist = Vector2Distance(enemies[i].position, enemies[j].position);
                            if (chainDist < 300.0f && chainDist < closestDist) {
                                closestDist = chainDist;
                                closestIdx = j;
                            }
                        }
                        
                        // Redirect to new target
                        if (closestIdx >= 0) {
                            Vector2 toTarget = Vector2Subtract(enemies[closestIdx].position, bolt.position);
                            bolt.velocity = Vector2Scale(Vector2Normalize(toTarget), 600.0f);
                        }
                    } else {
                        bolt.active = false;  // No more chains
                    }
                    break;
                }
            }
        }
    }
    
    // Update Blade Rifts (damage over time fields)
    for (auto& rift : bladeRifts) {
        if (rift.active) {
            rift.Update(dt);
            
            // Damage enemies in range
            for (auto& enemy : enemies) {
                if (enemy.active && enemy.spawned) {
                    float dist = Vector2Distance(rift.position, enemy.position);
                    if (dist < rift.GetRadius()) {
                        // Deal damage per second
                        float damage = rift.damagePerSecond * dt;
                        enemy.TakeDamage(damage);
                        
                        // Show damage number occasionally
                        if ((int)(GetTime() * 5.0f) % 2 == 0) {
                            DamageNumber dmgNum;
                            dmgNum.Init(enemy.position, damage, RED, false, false);
                            damageNumbers.push_back(dmgNum);
                        }
                    }
                }
            }
        }
    }
    
    // Update Seeking Arrows (homing projectiles)
    for (auto& arrow : seekingArrows) {
        if (arrow.active && arrow.targetEnemyIndex >= 0 && arrow.targetEnemyIndex < (int)enemies.size()) {
            Enemy& target = enemies[arrow.targetEnemyIndex];
            
            if (target.active && target.spawned) {
                arrow.Update(dt, target.position);
                
                // Check collision
                float dist = Vector2Distance(arrow.position, target.position);
                if (dist < 15.0f) {
                    // Hit! Always crit
                    float critDamage = arrow.damage * player.critDamageMultiplier;
                    target.TakeDamage(critDamage);
                    
                    DamageNumber dmgNum;
                    dmgNum.Init(target.position, critDamage, GOLD, false, true);
                    damageNumbers.push_back(dmgNum);
                    
                    arrow.active = false;
                }
            } else {
                arrow.active = false;  // Target died
            }
        } else {
            arrow.Update(dt, {0, 0});
        }
    }
    
    // Update Frost Blasts (ice explosions)
    for (auto& frost : frostBlasts) {
        if (frost.active) {
            frost.Update(dt);
            
            // Damage and slow enemies on first frame
            if (!frost.hasExploded) {
                frost.hasExploded = true;
                
                for (auto& enemy : enemies) {
                    if (enemy.active && enemy.spawned) {
                        float dist = Vector2Distance(frost.position, enemy.position);
                        if (dist < frost.GetRadius()) {
                            enemy.TakeDamage(frost.damage);
                            
                            // Slow enemy
                            enemy.speed *= (1.0f - frost.slowPercent / 100.0f);
                            
                            DamageNumber dmgNum;
                            dmgNum.Init(enemy.position, frost.damage, SKYBLUE, false, false);
                            damageNumbers.push_back(dmgNum);
                        }
                    }
                }
            }
        }
    }
    
    // Remove expired god ability projectiles
    zeusBolts.erase(
        std::remove_if(zeusBolts.begin(), zeusBolts.end(),
            [](const ZeusBolt& b) { return !b.active; }),
        zeusBolts.end()
    );
    
    bladeRifts.erase(
        std::remove_if(bladeRifts.begin(), bladeRifts.end(),
            [](const BladeRift& r) { return !r.active; }),
        bladeRifts.end()
    );
    
    seekingArrows.erase(
        std::remove_if(seekingArrows.begin(), seekingArrows.end(),
            [](const SeekingArrow& a) { return !a.active; }),
        seekingArrows.end()
    );
    
    frostBlasts.erase(
        std::remove_if(frostBlasts.begin(), frostBlasts.end(),
            [](const FrostBlast& f) { return !f.active; }),
        frostBlasts.end()
    );
    
    // Update damage numbers
    for (auto& dmgNum : damageNumbers) {
        dmgNum.Update(dt);
    }
    
    // Remove expired damage numbers
    damageNumbers.erase(
        std::remove_if(damageNumbers.begin(), damageNumbers.end(),
            [](const DamageNumber& dn) { return dn.IsExpired(); }),
        damageNumbers.end()
    );
    
    // Continuous spawning based on player level
    gameTime += dt;
    runDuration += dt;
    
    // BOSS SPAWNING SYSTEM
    // Boss 1: 5 minutes (300s) - CRUSHER
    if (runDuration >= 300.0f && !bossSpawned[0]) {
        bossSpawned[0] = true;
        currentBoss = new Boss();
        currentBoss->Init(BOSS_CRUSHER, player.position);
        enemies.clear();  // Clear regular enemies for boss fight
        
        // Switch to boss music
        if (audioLoaded) {
            StopMusicStream(gameplayMusic);
            PlayMusicStream(bossMusic);
        }
        
        // Boss warning message
        DamageNumber warning;
        warning.Init({WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT / 2.0f}, 0, RED, false);
        damageNumbers.push_back(warning);
    }
    
    // Boss 2: 10 minutes (600s) - SWARM LORD
    if (runDuration >= 600.0f && !bossSpawned[1]) {
        bossSpawned[1] = true;
        currentBoss = new Boss();
        currentBoss->Init(BOSS_SWARM_LORD, player.position);
        enemies.clear();  // Clear regular enemies for boss fight
        
        // Switch to boss music
        if (audioLoaded) {
            StopMusicStream(gameplayMusic);
            PlayMusicStream(bossMusic);
        }
    }
    
    // Boss 3: 15 minutes (900s) - REAPER (final boss)
    if (runDuration >= 900.0f && !bossSpawned[2]) {
        bossSpawned[2] = true;
        currentBoss = new Boss();
        currentBoss->Init(BOSS_REAPER, player.position);
        enemies.clear();  // Clear regular enemies for boss fight
        
        // Switch to boss music
        if (audioLoaded) {
            StopMusicStream(gameplayMusic);
            PlayMusicStream(bossMusic);
        }
    }
    
    // Update active boss
    if (currentBoss != nullptr && currentBoss->active) {
        currentBoss->Update(dt, player.position, bossProjectiles, enemies);
        
        // Boss collision with player
        if (currentBoss->CollidesWith(player.position, PLAYER_SIZE * 0.5f)) {
            float oldHealth = player.health;
            player.TakeDamage(currentBoss->damage);
            
            if (oldHealth > player.health) {
                AddScreenShake(5.0f);  // Big shake for boss hit
                DamageNumber dmgNum;
                dmgNum.Init(player.position, currentBoss->damage, RED, false);
                damageNumbers.push_back(dmgNum);
            }
            
            if (!player.alive) {
                gameOver = true;
                
                // Update high scores on death
                if ((int)runDuration > bestSurvivalTime) bestSurvivalTime = (int)runDuration;
                if (enemiesKilled > bestKillCount) bestKillCount = enemiesKilled;
                if (player.playerLevel > bestLevel) bestLevel = player.playerLevel;
                SaveHighScores();
            }
        }
        
        // Check if boss defeated
        if (currentBoss->defeated) {
            int bossIndex = -1;
            if (currentBoss->type == BOSS_CRUSHER) bossIndex = 0;
            else if (currentBoss->type == BOSS_SWARM_LORD) bossIndex = 1;
            else if (currentBoss->type == BOSS_REAPER) bossIndex = 2;
            
            if (bossIndex >= 0) {
                bossDefeated[bossIndex] = true;
                
                // Boss rewards
                soulsThisRun += 50;  // Soul bonus
                player.coins += 100;  // Big coin bonus
                player.currentExp += 500;  // Huge EXP reward
                
                // Show reward message
                DamageNumber reward;
                reward.Init(currentBoss->position, 500, {255, 215, 0, 255}, true);
                damageNumbers.push_back(reward);
                
                // Check final victory (defeated Reaper)
                if (bossIndex == 2) {
                    victory = true;
                    gameOver = true;
                    soulsThisRun += 200;  // Victory bonus
                    
                    // Update high scores
                    if ((int)runDuration > bestSurvivalTime) bestSurvivalTime = (int)runDuration;
                    if (enemiesKilled > bestKillCount) bestKillCount = enemiesKilled;
                    if (player.playerLevel > bestLevel) bestLevel = player.playerLevel;
                    SaveHighScores();
                    
                    return;
                } else {
                    // Return to gameplay music after defeating non-final boss
                    if (audioLoaded) {
                        StopMusicStream(bossMusic);
                        PlayMusicStream(gameplayMusic);
                    }
                }
            }
            
            delete currentBoss;
            currentBoss = nullptr;
        }
    }
    
    // Update boss projectiles
    for (auto& proj : bossProjectiles) {
        if (proj.active) {
            proj.Update(dt);
            
            // Check collision with player
            if (proj.CollidesWith(player.position, PLAYER_SIZE * 0.5f)) {
                player.TakeDamage(proj.damage);
                proj.active = false;
                AddScreenShake(4.0f);
                
                DamageNumber dmgNum;
                dmgNum.Init(player.position, proj.damage, ORANGE, false);
                damageNumbers.push_back(dmgNum);
                
                if (!player.alive) {
                    gameOver = true;
                    
                    // Update high scores on death
                    if ((int)runDuration > bestSurvivalTime) bestSurvivalTime = (int)runDuration;
                    if (enemiesKilled > bestKillCount) bestKillCount = enemiesKilled;
                    if (player.playerLevel > bestLevel) bestLevel = player.playerLevel;
                    SaveHighScores();
                }
            }
        }
    }
    
    // Remove inactive boss projectiles
    bossProjectiles.erase(
        std::remove_if(bossProjectiles.begin(), bossProjectiles.end(),
            [](const BossProjectile& p) { return !p.active; }),
        bossProjectiles.end()
    );
    
    // Check for victory (survived 15 minutes) - OLD SYSTEM (now boss-based)
    // Victory now requires defeating final boss
    
    //
    // Update difficulty over time (MUCH slower increase for fun gameplay!)
    difficultyMultiplier = 1.0f + (gameTime / 360.0f);  // +1 difficulty every 6 minutes (was 4)
    
    // Dynamic max enemies based on player level and time (reduced scaling)
    maxEnemies = baseMaxEnemies + (player.playerLevel * 2) + (int)(gameTime / 120.0f) * 3;
    if (maxEnemies > 120) maxEnemies = 120;  // Hard cap for performance (was 150)
    
    // Count active enemies
    currentEnemyCount = 0;
    for (const auto& enemy : enemies) {
        if (enemy.active) currentEnemyCount++;
    }
    
    // Only spawn if no boss active and below enemy cap
    if (currentBoss == nullptr && currentEnemyCount < maxEnemies) {
        spawnWaveTimer += dt;
        
        // Calculate dynamic wave cooldown (faster at low enemy counts)
        float targetCooldown;
        if (currentEnemyCount < maxEnemies * 0.2f) {
            targetCooldown = 1.5f;  // Fast when very empty (was 1s)
        } else if (currentEnemyCount < maxEnemies * 0.5f) {
            targetCooldown = 3.0f;  // Medium speed (was 2.5s)
        } else {
            targetCooldown = 5.0f;  // Slow down when near cap (was 4s)
        }
        spawnWaveCooldown = targetCooldown / difficultyMultiplier;
        
        // Spawn wave
        if (spawnWaveTimer >= spawnWaveCooldown) {
            spawnWaveTimer = 0.0f;
            
            // Calculate enemies per wave - conservative early game, gradual increase
            int baseEnemiesPerWave;
            if (gameTime < 90.0f) {
                // First 1.5 minutes: 1-2 enemies per wave (was 60s)
                baseEnemiesPerWave = 1 + (int)(gameTime / 45.0f);
            } else if (gameTime < 240.0f) {
                // Minutes 1.5-4: 2-4 enemies per wave (was 3 min)
                baseEnemiesPerWave = 2 + (int)((gameTime - 90.0f) / 75.0f);
            } else {
                // After 4 minutes: scale slowly
                baseEnemiesPerWave = 3 + (int)((gameTime - 240.0f) / 180.0f);
            }
            
            enemiesPerWave = (int)(baseEnemiesPerWave * difficultyMultiplier);
            if (enemiesPerWave > 8) enemiesPerWave = 8;  // Cap at 8 per wave (was 10)
            
            // Spawn the wave (but respect max enemy cap)
            for (int i = 0; i < enemiesPerWave && currentEnemyCount < maxEnemies; i++) {
                Enemy enemy;
                enemy.Init(player.position, player.playerLevel);
                enemies.push_back(enemy);
                currentEnemyCount++;
            }
        }
    }
    
    // Update enemies
    for (auto& enemy : enemies) {
        if (enemy.active) {
            enemy.Update(dt, player.position);
            
            // SHOOTER: Fire projectiles at player
            if (enemy.type == ENEMY_SHOOTER && enemy.spawned && enemy.shootTimer >= 2.0f) {
                enemy.shootTimer = 0.0f;
                EnemyProjectile proj;
                proj.Init(enemy.position, player.position, enemy.damage * 0.8f);
                enemyProjectiles.push_back(proj);
            }
            
            // TELEPORTER: Randomly teleport
            if (enemy.type == ENEMY_TELEPORTER && enemy.spawned && enemy.teleportTimer >= 3.0f) {
                enemy.teleportTimer = 0.0f;
                // Teleport near player (within camera view range)
                float angle = GetRandomValue(0, 360) * DEG2RAD;
                float distance = (float)GetRandomValue(300, 600);
                enemy.position.x = player.position.x + cosf(angle) * distance;
                enemy.position.y = player.position.y + sinf(angle) * distance;
                
                // Clamp to world bounds
                float minX = BORDER_SIZE + 50;
                float maxX = WORLD_WIDTH - BORDER_SIZE - 50;
                float minY = BORDER_SIZE + 50;
                float maxY = WORLD_HEIGHT - BORDER_SIZE - 50;
                if (enemy.position.x < minX) enemy.position.x = minX;
                if (enemy.position.x > maxX) enemy.position.x = maxX;
                if (enemy.position.y < minY) enemy.position.y = minY;
                if (enemy.position.y > maxY) enemy.position.y = maxY;
                
                // Particle effect
                for (int i = 0; i < 15; i++) {
                    SpawnExplosion(enemy.position, VIOLET, 8);
                }
            }
            
            // HEALER: Heal nearby enemies
            if (enemy.type == ENEMY_HEALER && enemy.spawned && enemy.healTimer >= 3.0f) {
                enemy.healTimer = 0.0f;
                int healedCount = 0;
                for (auto& nearbyEnemy : enemies) {
                    if (&nearbyEnemy != &enemy && nearbyEnemy.active && nearbyEnemy.spawned) {
                        float dist = Vector2Distance(enemy.position, nearbyEnemy.position);
                        if (dist < 150.0f && nearbyEnemy.health < nearbyEnemy.maxHealth) {
                            float healAmount = nearbyEnemy.maxHealth * 0.15f;  // Heal 15%
                            nearbyEnemy.health += healAmount;
                            if (nearbyEnemy.health > nearbyEnemy.maxHealth) {
                                nearbyEnemy.health = nearbyEnemy.maxHealth;
                            }
                            // Visual feedback
                            DamageNumber healNum;
                            healNum.Init(nearbyEnemy.position, (int)healAmount, GREEN, true);
                            damageNumbers.push_back(healNum);
                            healedCount++;
                            if (healedCount >= 3) break;  // Max 3 heals per cast
                        }
                    }
                }
                // Particle effect
                if (healedCount > 0) {
                    for (int i = 0; i < 10; i++) {
                        SpawnExplosion(enemy.position, GREEN, 6);
                    }
                }
            }
            
            // Check collision with player
            if (enemy.CollidesWith(player.position, PLAYER_SIZE * 0.5f)) {
                float oldHealth = player.health;
                player.TakeDamage(enemy.damage);
                
                // Show damage number on player
                if (oldHealth > player.health) {
                    AddScreenShake(3.0f);  // Bigger shake when player takes damage
                    DamageNumber dmgNum;
                    dmgNum.Init(player.position, enemy.damage, RED, false);
                    damageNumbers.push_back(dmgNum);
                }
                
                if (!player.alive) {
                    gameOver = true;
                    
                    // Update high scores on death
                    if ((int)runDuration > bestSurvivalTime) bestSurvivalTime = (int)runDuration;
                    if (enemiesKilled > bestKillCount) bestKillCount = enemiesKilled;
                    if (player.playerLevel > bestLevel) bestLevel = player.playerLevel;
                    SaveHighScores();
                }
            }
        }
    }
    
    // Update enemy projectiles
    for (auto& proj : enemyProjectiles) {
        if (proj.active) {
            proj.Update(dt);
            
            // Check collision with player (but not if dashing - invulnerable!)
            if (proj.CollidesWith(player.position, PLAYER_SIZE * 0.5f)) {
                // Only deactivate projectile if player actually takes damage
                if (!player.isDashing) {
                    proj.active = false;
                    float oldHealth = player.health;
                    player.TakeDamage(proj.damage);
                    
                    if (oldHealth > player.health) {
                        AddScreenShake(2.0f);
                        DamageNumber dmgNum;
                        dmgNum.Init(player.position, proj.damage, PURPLE, false);
                        damageNumbers.push_back(dmgNum);
                    }
                    
                    if (!player.alive) {
                        gameOver = true;
                        if ((int)runDuration > bestSurvivalTime) bestSurvivalTime = (int)runDuration;
                        if (enemiesKilled > bestKillCount) bestKillCount = enemiesKilled;
                        if (player.playerLevel > bestLevel) bestLevel = player.playerLevel;
                        SaveHighScores();
                    }
                }
                // If dashing, bullet passes through player (no deactivation)
            }
        }
    }
    
    // Remove inactive enemy projectiles
    enemyProjectiles.erase(
        std::remove_if(enemyProjectiles.begin(), enemyProjectiles.end(),
            [](const EnemyProjectile& p) { return !p.active; }),
        enemyProjectiles.end()
    );
    
    // Check orbiting circles collision with enemies (if magic unlocked)
    if (player.hasMagic) {
        const float ORBIT_CIRCLE_SIZE = 15.0f;
        int ORBIT_DAMAGE = 2 * player.magicLevel; // Scales with magic level
        Vector2 circle1Pos, circle2Pos;
        player.GetOrbitPositions(circle1Pos, circle2Pos);
        
        // Orbit Fire - leave damage trail
        if (player.hasOrbitFire) {
            // Spawn fire trails at regular intervals (every 0.1 seconds)
            static float fireTrailTimer = 0.0f;
            fireTrailTimer += dt;
            if (fireTrailTimer >= 0.1f) {
                fireTrailTimer = 0.0f;
                
                FireTrail trail1, trail2;
                trail1.Init(circle1Pos, ORBIT_DAMAGE / 2);
                trail2.Init(circle2Pos, ORBIT_DAMAGE / 2);
                fireTrails.push_back(trail1);
                fireTrails.push_back(trail2);
            }
        }
        
        for (auto& enemy : enemies) {
            if (!enemy.active || !enemy.spawned) continue;
            
            // Check collision with first orbit circle
            if (enemy.CollidesWith(circle1Pos, ORBIT_CIRCLE_SIZE)) {
                enemy.TakeDamage(ORBIT_DAMAGE);
                totalDamageDealt += ORBIT_DAMAGE;  // Track DPS
                
                // Show damage number
                DamageNumber dmgNum;
                dmgNum.Init(enemy.position, ORBIT_DAMAGE, PURPLE, false);
                damageNumbers.push_back(dmgNum);
                
                if (!enemy.active) {
                    score += 10;
                    enemiesKilled++;
                    AddScreenShake(2.0f);  // Screen shake on kill
                    SpawnExplosion(enemy.position, PURPLE, 12);  // Orbit kill particles
                    
                    // Soul drop (5% chance for 1-3 souls)
                    if (GetRandomValue(1, 100) <= 5) {
                        int soulDrop = GetRandomValue(1, 3);
                        soulsThisRun += soulDrop;
                    }
                    
                    // Add coins directly
                    int coinValue = GetRandomValue(2, 5);
                    player.coins += coinValue;
                    
                    // Show coin gain
                    DamageNumber dmgNum2;
                    dmgNum2.Init(enemy.position, coinValue, {255, 215, 0, 255}, true);
                    damageNumbers.push_back(dmgNum2);
                    
                    // Spawn EXP orb at enemy position (luck increases value)
                    float luckBonus = 1.0f + (g_MetaProgression.GetUpgradeValue(META_LUCK) / 100.0f);
                    ExpOrb orb;
                    orb.Init(enemy.position, enemy.expValue * luckBonus);
                    expOrbs.push_back(orb);
                }
            }
            
            // Check collision with second orbit circle
            if (enemy.active && enemy.CollidesWith(circle2Pos, ORBIT_CIRCLE_SIZE)) {
                enemy.TakeDamage(ORBIT_DAMAGE);
                totalDamageDealt += ORBIT_DAMAGE;  // Track DPS
                
                // Show damage number
                DamageNumber dmgNum;
                dmgNum.Init(enemy.position, ORBIT_DAMAGE, PURPLE, false);
                damageNumbers.push_back(dmgNum);
                
                if (!enemy.active) {
                    score += 10;
                    enemiesKilled++;
                    AddScreenShake(2.0f);  // Screen shake on kill
                    SpawnExplosion(enemy.position, PURPLE, 12);  // Orbit kill particles
                    
                    // Soul drop (5% chance for 1-3 souls)
                    if (GetRandomValue(1, 100) <= 5) {
                        int soulDrop = GetRandomValue(1, 3);
                        soulsThisRun += soulDrop;
                    }
                    
                    // Add coins directly
                    int coinValue = GetRandomValue(2, 5);
                    player.coins += coinValue;
                    
                    // Show coin gain
                    DamageNumber dmgNum3;
                    dmgNum3.Init(enemy.position, coinValue, {255, 215, 0, 255}, true);
                    damageNumbers.push_back(dmgNum3);
                    
                    // Spawn EXP orb at enemy position (luck increases value)
                    float luckBonus = 1.0f + (g_MetaProgression.GetUpgradeValue(META_LUCK) / 100.0f);
                    ExpOrb orb;
                    orb.Init(enemy.position, enemy.expValue * luckBonus);
                    expOrbs.push_back(orb);
                }
            }
        }
    }
    
    // Check bullet-enemy collisions
    for (auto& bullet : bullets) {
        if (!bullet.active) continue;
        
        for (size_t enemyIdx = 0; enemyIdx < enemies.size(); enemyIdx++) {
            auto& enemy = enemies[enemyIdx];
            if (!enemy.active) continue;
            
            // Bouncing Shots - skip enemies we've already hit
            bool alreadyHit = false;
            for (int hitIdx : bullet.hitEnemyIndices) {
                if (hitIdx == (int)enemyIdx) {
                    alreadyHit = true;
                    break;
                }
            }
            if (alreadyHit) continue;
            
            if (enemy.CollidesWith(bullet.position, BULLET_SIZE)) {
                // Track that we hit this enemy (for bouncing)
                bullet.hitEnemyIndices.push_back((int)enemyIdx);
                
                // Piercing Shots - bullets pass through enemies
                // Bouncing Shots - bullets bounce to next enemy
                bool shouldDeactivate = true;
                if (player.hasPiercingShots) {
                    shouldDeactivate = false;
                }
                if (player.hasBouncingShots && bullet.bouncesRemaining > 0) {
                    shouldDeactivate = false;
                }
                
                if (shouldDeactivate) {
                    bullet.active = false;
                }
                
                // Calculate damage with multiplier (for bouncing falloff)
                int baseDamage = player.gunWeapon.GetDamage();
                int damage = (int)(baseDamage * bullet.damageMultiplier);
                
                // Critical hit chance (15%)
                bool isCrit = GetRandomValue(1, 100) <= 15;
                if (isCrit) {
                    damage *= 2;
                    AddScreenShake(1.5f);  // Extra shake for crits
                }
                
                enemy.TakeDamage(damage);
                totalDamageDealt += damage;  // Track DPS
                
                // Show damage number (yellow for crits!)
                DamageNumber dmgNum;
                Color dmgColor = isCrit ? GOLD : player.gunWeapon.color;
                dmgNum.Init(enemy.position, damage, dmgColor, isCrit);  // Crits show as "+" numbers
                damageNumbers.push_back(dmgNum);
                
                // Explosive Shots - create explosion with area damage
                if (player.hasExplosiveShots) {
                    float explosionRadius = 80.0f;
                    int explosionDamage = baseDamage / 2; // 50% of base damage to area
                    
                    // Spawn explosion particles
                    SpawnExplosion(bullet.position, ORANGE, 25);
                    AddScreenShake(3.0f);
                    
                    // Damage all enemies in radius
                    for (auto& nearbyEnemy : enemies) {
                        if (!nearbyEnemy.active) continue;
                        float dist = Vector2Distance(bullet.position, nearbyEnemy.position);
                        if (dist <= explosionRadius && &nearbyEnemy != &enemy) {
                            nearbyEnemy.TakeDamage(explosionDamage);
                            totalDamageDealt += explosionDamage;
                            
                            // Show explosion damage numbers
                            DamageNumber explDmg;
                            explDmg.Init(nearbyEnemy.position, explosionDamage, ORANGE, false);
                            damageNumbers.push_back(explDmg);
                            
                            if (!nearbyEnemy.active) {
                                score += 10;
                                enemiesKilled++;
                                SpawnExplosion(nearbyEnemy.position, ORANGE, 15);
                                
                                // Soul/coin/exp drops for explosion kills
                                if (GetRandomValue(1, 100) <= 5) {
                                    soulsThisRun += GetRandomValue(1, 3);
                                }
                                player.coins += GetRandomValue(2, 5);
                                float luckBonus = 1.0f + (g_MetaProgression.GetUpgradeValue(META_LUCK) / 100.0f);
                                ExpOrb explOrb;
                                explOrb.Init(nearbyEnemy.position, nearbyEnemy.expValue * luckBonus);
                                expOrbs.push_back(explOrb);
                            }
                        }
                    }
                }
                
                if (!enemy.active) {
                    score += 10;
                    enemiesKilled++;
                    AddScreenShake(2.0f);  // Screen shake on kill
                    SpawnExplosion(enemy.position, player.gunWeapon.color, 15);  // Bullet kill particles (more!)
                    
                    // SPLITTER: Spawn 2 smaller enemies on death
                    if (enemy.type == ENEMY_SPLITTER && !enemy.isSplit) {
                        for (int i = 0; i < 2; i++) {
                            Enemy splitEnemy;
                            Vector2 offset = {(i == 0 ? -20.0f : 20.0f), 0.0f};
                            splitEnemy.InitAsSplit(Vector2Add(enemy.position, offset), (int)(runDuration / 60.0f) + 1);
                            enemies.push_back(splitEnemy);
                        }
                        // Extra particles for split
                        for (int i = 0; i < 20; i++) {
                            SpawnExplosion(enemy.position, PINK, 10);
                        }
                    }
                    
                    // Soul drop (5% chance for 1-3 souls)
                    if (GetRandomValue(1, 100) <= 5) {
                        int soulDrop = GetRandomValue(1, 3);
                        soulsThisRun += soulDrop;
                    }
                    
                    // Add coins directly
                    int coinValue = GetRandomValue(2, 5);
                    player.coins += coinValue;
                    
                    // EXP drop (with luck bonus)
                    float luckBonus = 1.0f + (g_MetaProgression.GetUpgradeValue(META_LUCK) / 100.0f);
                    ExpOrb expOrb;
                    expOrb.Init(enemy.position, enemy.expValue * luckBonus);
                    expOrbs.push_back(expOrb);
                    
                    // Show coin gain
                    DamageNumber dmgNum4;
                    dmgNum4.Init(enemy.position, coinValue, {255, 215, 0, 255}, true);
                    damageNumbers.push_back(dmgNum4);
                }
                
                // Splitting Shots - create 3 new bullets on impact (only once!)
                if (player.hasSplittingShots && shouldDeactivate && !bullet.hasSplit) {
                    // Calculate current bullet angle
                    float currentAngle = atan2f(bullet.velocity.y, bullet.velocity.x);
                    
                    // Create 3 split bullets at different angles
                    float spreadAngles[] = {-30.0f * DEG2RAD, 0.0f, 30.0f * DEG2RAD};
                    for (float angleOffset : spreadAngles) {
                        // Limit max bullets to prevent crash
                        if (bullets.size() >= 500) break;
                        
                        Bullet splitBullet;
                        float newAngle = currentAngle + angleOffset;
                        splitBullet.Init(bullet.position, newAngle, bullet.weaponIndex, bullet.color);
                        splitBullet.damageMultiplier = 0.5f; // Half damage for split bullets
                        splitBullet.hasSplit = true; // Mark as split so it won't split again
                        bullets.push_back(splitBullet);
                    }
                    
                    // Visual feedback
                    SpawnExplosion(bullet.position, bullet.color, 10);
                }
                
                // Bouncing Shots - redirect bullet to nearest unhit enemy
                if (player.hasBouncingShots && bullet.bouncesRemaining > 0) {
                    bullet.bouncesRemaining--;
                    bullet.damageMultiplier *= 0.5f; // Lose 50% damage on each bounce
                    
                    // Find nearest enemy we haven't hit yet
                    float closestDist = 999999.0f;
                    int closestIdx = -1;
                    for (size_t i = 0; i < enemies.size(); i++) {
                        if (!enemies[i].active) continue;
                        
                        // Check if we already hit this enemy
                        bool wasHit = false;
                        for (int hitIdx : bullet.hitEnemyIndices) {
                            if (hitIdx == (int)i) {
                                wasHit = true;
                                break;
                            }
                        }
                        if (wasHit) continue;
                        
                        float dist = Vector2Distance(bullet.position, enemies[i].position);
                        if (dist < closestDist) {
                            closestDist = dist;
                            closestIdx = i;
                        }
                    }
                    
                    // Redirect bullet to closest unhit enemy
                    if (closestIdx != -1) {
                        Vector2 dir = Vector2Subtract(enemies[closestIdx].position, bullet.position);
                        dir = Vector2Normalize(dir);
                        bullet.velocity = Vector2Scale(dir, BULLET_SPEED);
                    }
                }
                
                break; // Only hit one enemy per frame
            }
        }
    }
    
    // BOSS DAMAGE FROM BULLETS
    if (currentBoss != nullptr && currentBoss->active) {
        for (auto& bullet : bullets) {
            if (!bullet.active) continue;
            
            float dist = Vector2Distance(bullet.position, currentBoss->position);
            if (dist < (currentBoss->size + BULLET_SIZE)) {
                // Hit boss
                int baseDamage = player.gunWeapon.GetDamage();
                
                // Critical hit (10% chance)
                bool isCrit = GetRandomValue(1, 100) <= 10;
                int damage = isCrit ? baseDamage * 2 : baseDamage;
                damage *= bullet.damageMultiplier;  // Apply bounce/split falloff
                
                currentBoss->TakeDamage(damage);
                bullet.active = false;
                totalDamageDealt += damage;
                AddScreenShake(2.0f);
                
                // Show damage number
                DamageNumber dmgNum;
                Color dmgColor = isCrit ? GOLD : player.gunWeapon.color;
                dmgNum.Init(currentBoss->position, damage, dmgColor, false);
                damageNumbers.push_back(dmgNum);
                
                // Particles
                SpawnExplosion(bullet.position, player.gunWeapon.color, 8);
            }
        }
    }
    
    // BOSS DAMAGE FROM MAGIC
    if (currentBoss != nullptr && currentBoss->active) {
        // Orbit collision
        if (player.hasMagic) {
            const float ORBIT_CIRCLE_SIZE = 15.0f;
            int ORBIT_DAMAGE = 2 * player.magicLevel;
            Vector2 circle1Pos, circle2Pos;
            player.GetOrbitPositions(circle1Pos, circle2Pos);
            
            // Check both orbits
            if (Vector2Distance(circle1Pos, currentBoss->position) < (ORBIT_CIRCLE_SIZE + currentBoss->size)) {
                currentBoss->TakeDamage(ORBIT_DAMAGE);
                totalDamageDealt += ORBIT_DAMAGE;
                
                DamageNumber dmgNum;
                dmgNum.Init(currentBoss->position, ORBIT_DAMAGE, PURPLE, false);
                damageNumbers.push_back(dmgNum);
                
                // Orbit Fire
                if (player.hasOrbitFire) {
                    FireTrail trail;
                    trail.Init(circle1Pos, ORBIT_DAMAGE * 2);
                    fireTrails.push_back(trail);
                }
            }
            
            if (Vector2Distance(circle2Pos, currentBoss->position) < (ORBIT_CIRCLE_SIZE + currentBoss->size)) {
                currentBoss->TakeDamage(ORBIT_DAMAGE);
                totalDamageDealt += ORBIT_DAMAGE;
                
                DamageNumber dmgNum;
                dmgNum.Init(currentBoss->position, ORBIT_DAMAGE, PURPLE, false);
                damageNumbers.push_back(dmgNum);
                
                // Orbit Fire
                if (player.hasOrbitFire) {
                    FireTrail trail;
                    trail.Init(circle2Pos, ORBIT_DAMAGE * 2);
                    fireTrails.push_back(trail);
                }
            }
        }
        
        // Thunder/Tornado can also hit boss
        for (auto& lightning : lightnings) {
            if (lightning.hit) continue;
            
            float dist = Vector2Distance(lightning.targetPos, currentBoss->position);
            if (dist < currentBoss->size) {
                currentBoss->TakeDamage(lightning.damage);
                lightning.hit = true;
                totalDamageDealt += lightning.damage;
                
                DamageNumber dmgNum;
                dmgNum.Init(currentBoss->position, lightning.damage, YELLOW, false);
                damageNumbers.push_back(dmgNum);
            }
        }
        
        for (auto& tornado : tornadoes) {
            float dist = Vector2Distance(tornado.position, currentBoss->position);
            if (dist < (tornado.size + currentBoss->size)) {
                if (tornado.damageTimer <= 0.0f) {
                    currentBoss->TakeDamage(tornado.damage);
                    tornado.damageTimer = 0.2f;
                    totalDamageDealt += tornado.damage;
                    
                    DamageNumber dmgNum;
                    dmgNum.Init(currentBoss->position, tornado.damage, GREEN, false);
                    damageNumbers.push_back(dmgNum);
                }
            }
        }
        
        // Fire trails
        for (auto& trail : fireTrails) {
            if (!trail.CanDamage()) continue;
            
            float dist = Vector2Distance(trail.position, currentBoss->position);
            if (dist <= trail.radius) {
                currentBoss->TakeDamage(trail.damage);
                trail.ResetDamageTimer();
                totalDamageDealt += trail.damage;
                
                DamageNumber dmgNum;
                dmgNum.Init(currentBoss->position, trail.damage, ORANGE, false);
                damageNumbers.push_back(dmgNum);
            }
        }
    }
    
    // Remove inactive entities
    bullets.erase(
        std::remove_if(bullets.begin(), bullets.end(), 
            [](const Bullet& b) { return !b.active; }),
        bullets.end()
    );
    
    enemies.erase(
        std::remove_if(enemies.begin(), enemies.end(), 
            [](const Enemy& e) { return !e.active; }),
        enemies.end()
    );
    
    // Update EXP orbs
    for (auto& orb : expOrbs) {
        orb.Update(dt, player.position);
        
        // Collect EXP when orb is collected
        if (orb.collected) {
            player.AddExp(orb.expValue);
            
            // Show EXP gain
            DamageNumber dmgNum;
            dmgNum.Init(player.position, orb.expValue, {100, 200, 255, 255}, true);
            damageNumbers.push_back(dmgNum);
        }
    }
    
    // Remove expired/collected orbs
    expOrbs.erase(
        std::remove_if(expOrbs.begin(), expOrbs.end(),
            [](const ExpOrb& orb) { return orb.IsExpired(); }),
        expOrbs.end()
    );
    
    // Update particles
    for (auto& particle : particles) {
        particle.Update(dt);
    }
    
    // Remove expired particles
    particles.erase(
        std::remove_if(particles.begin(), particles.end(),
            [](const Particle& p) { return p.IsExpired(); }),
        particles.end()
    );
    
    // Orbit Fire - update and apply damage from fire trails
    for (auto& trail : fireTrails) {
        trail.Update(dt);
        
        if (trail.CanDamage()) {
            trail.ResetDamageTimer();
            
            // Check collision with enemies
            for (auto& enemy : enemies) {
                if (!enemy.active) continue;
                
                float dist = Vector2Distance(trail.position, enemy.position);
                if (dist <= trail.radius) {
                    enemy.TakeDamage(trail.damage);
                    totalDamageDealt += trail.damage;
                    
                    // Show damage number
                    DamageNumber dmgNum;
                    dmgNum.Init(enemy.position, trail.damage, ORANGE, false);
                    damageNumbers.push_back(dmgNum);
                    
                    if (!enemy.active) {
                        score += 10;
                        enemiesKilled++;
                        SpawnExplosion(enemy.position, ORANGE, 10);
                        
                        // Drops
                        if (GetRandomValue(1, 100) <= 5) {
                            soulsThisRun += GetRandomValue(1, 3);
                        }
                        player.coins += GetRandomValue(2, 5);
                        float luckBonus = 1.0f + (g_MetaProgression.GetUpgradeValue(META_LUCK) / 100.0f);
                        ExpOrb orb;
                        orb.Init(enemy.position, enemy.expValue * luckBonus);
                        expOrbs.push_back(orb);
                    }
                }
            }
        }
    }
    
    // Remove expired fire trails
    fireTrails.erase(
        std::remove_if(fireTrails.begin(), fireTrails.end(),
            [](const FireTrail& t) { return t.IsExpired(); }),
        fireTrails.end()
    );
    
    // Check for level up
    if (player.CanLevelUp()) {
        GenerateUpgradeCards();
        showingUpgradeCards = true;
    }
}
