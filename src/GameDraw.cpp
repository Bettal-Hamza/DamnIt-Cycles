#include "../include/Game.h"
#include "../include/MetaProgression.h"
#include <cstring>

void Game::Draw() {
    switch (currentState) {
        case STATE_MAIN_MENU:
            DrawMainMenu();
            break;
        case STATE_UPGRADE_SHOP:
            DrawUpgradeShop();
            break;
        case STATE_PAUSED:
            DrawPaused();
            break;
        case STATE_PLAYING:
            // Draw game (existing code)
            {
    // Apply screen shake to camera
    Vector2 shakeOffset = {0, 0};
    if (screenShake > 0.0f) {
        shakeOffset.x = (GetRandomValue(-100, 100) / 100.0f) * screenShake;
        shakeOffset.y = (GetRandomValue(-100, 100) / 100.0f) * screenShake;
    }
    
    // Use world camera with screen shake
    Camera2D camera = worldCamera;
    camera.offset.x += shakeOffset.x;
    camera.offset.y += shakeOffset.y;
    
    BeginMode2D(camera);
    
    // Draw huge world background with gradient
    Color bgDark = {20, 25, 35, 255};
    Color bgLight = {35, 40, 55, 255};
    
    // Draw world background (full world size)
    DrawRectangleGradientV(0, 0, WORLD_WIDTH, WORLD_HEIGHT, bgDark, bgLight);
    
    // Draw animated grid pattern across the HUGE world
    float gridSize = 100.0f;
    
    // Only draw grid lines visible on screen for performance
    int startX = (int)((camera.target.x - WINDOW_WIDTH) / gridSize) * gridSize;
    int endX = (int)((camera.target.x + WINDOW_WIDTH) / gridSize) * gridSize;
    int startY = (int)((camera.target.y - WINDOW_HEIGHT) / gridSize) * gridSize;
    int endY = (int)((camera.target.y + WINDOW_HEIGHT) / gridSize) * gridSize;
    
    for (int x = startX; x < endX; x += (int)gridSize) {
        if (x >= 0 && x <= WORLD_WIDTH) {
            DrawLineEx({(float)x, (float)startY}, {(float)x, (float)endY}, 1.0f, Fade(SKYBLUE, 0.1f));
        }
    }
    for (int y = startY; y < endY; y += (int)gridSize) {
        if (y >= 0 && y <= WORLD_HEIGHT) {
            DrawLineEx({(float)startX, (float)y}, {(float)endX, (float)y}, 1.0f, Fade(SKYBLUE, 0.1f));
        }
    }
    
    // Draw world border (huge boundaries)
    DrawRectangleLinesEx({0, 0, (float)WORLD_WIDTH, (float)WORLD_HEIGHT}, BORDER_SIZE, Fade(RED, 0.5f));
    
    // Draw inner play area markers at world edges (visual feedback)
    Color borderGlow = {80, 200, 255, 100};
    Color borderMain = {40, 50, 70, 255};
    
    // Draw borders at world edges
    // Top border
    DrawRectangle(0, 0, WORLD_WIDTH, BORDER_SIZE, borderMain);
    DrawRectangle(0, BORDER_SIZE - 3, WORLD_WIDTH, 3, borderGlow);
    
    // Bottom border  
    DrawRectangle(0, WORLD_HEIGHT - BORDER_SIZE, WORLD_WIDTH, BORDER_SIZE, borderMain);
    DrawRectangle(0, WORLD_HEIGHT - BORDER_SIZE, WORLD_WIDTH, 3, borderGlow);
    
    // Left border
    DrawRectangle(0, 0, BORDER_SIZE, WORLD_HEIGHT, borderMain);
    DrawRectangle(BORDER_SIZE - 3, 0, 3, WORLD_HEIGHT, borderGlow);
    
    // Right border
    DrawRectangle(WORLD_WIDTH - BORDER_SIZE, 0, BORDER_SIZE, WORLD_HEIGHT, borderMain);
    DrawRectangle(WORLD_WIDTH - BORDER_SIZE, 0, 3, WORLD_HEIGHT, borderGlow);
    
    // Draw player
    if (player.alive) {
        player.Draw();
        player.DrawDashCooldown();  // Draw dash cooldown bar below player
        // player.DrawAbilityCooldowns();  // DISABLED - God abilities commented out
    }
    
    // Draw bullets
    for (auto& bullet : bullets) {
        if (bullet.active) {
            bullet.Draw();
        }
    }
    
    // Draw enemies
    for (auto& enemy : enemies) {
        if (enemy.active) {
            enemy.Draw();
        }
    }
    
    // Draw boss
    if (currentBoss != nullptr) {
        currentBoss->Draw();
    }
    
    // Draw boss projectiles
    for (auto& proj : bossProjectiles) {
        if (proj.active) {
            proj.Draw();
        }
    }
    
    // Draw enemy projectiles
    for (auto& proj : enemyProjectiles) {
        if (proj.active) {
            proj.Draw();
        }
    }
    
    // Draw EXP orbs
    for (auto& orb : expOrbs) {
        orb.Draw();
    }
    
    // Draw tornadoes (behind player but in front of enemies)
    for (auto& tornado : tornadoes) {
        tornado.Draw();
    }
    
    // Draw lightning strikes (on top of most things)
    for (auto& lightning : lightnings) {
        lightning.Draw();
    }
    
    //
    for (auto& bolt : zeusBolts) {
        if (bolt.active) bolt.Draw();
    }
    
    for (auto& rift : bladeRifts) {
        if (rift.active) rift.Draw();
    }
    
    for (auto& arrow : seekingArrows) {
        if (arrow.active) arrow.Draw();
    }
    
    for (auto& frost : frostBlasts) {
        if (frost.active) frost.Draw();
    }
    
    // Draw particles
    for (auto& particle : particles) {
        particle.Draw();
    }
    
    // Draw fire trails
    for (auto& trail : fireTrails) {
        trail.Draw();
    }
    
    // Draw damage numbers (on top of everything)
    for (auto& dmgNum : damageNumbers) {
        dmgNum.Draw();
    }
    
    // End camera mode before UI
    EndMode2D();
    
    //
    if (IsKeyDown(KEY_TAB)) {
        // Show cheat menu when TAB is held
        int menuX = 10;
        int menuY = WINDOW_HEIGHT - 320;
        int menuW = 280;
        int menuH = 310;
        
        Color menuBg = {15, 20, 30, 240};
        Color menuBorder = {255, 100, 100, 200};
        
        DrawRectangle(menuX, menuY, menuW, menuH, menuBg);
        DrawRectangleLines(menuX, menuY, menuW, menuH, menuBorder);
        
        DrawText("DEV CHEATS (Hold TAB)", menuX + 10, menuY + 8, 18, RED);
        
        int lineY = menuY + 35;
        int lineH = 20;
        Color textColor = {200, 200, 200, 255};
        
        DrawText("1-8: Epic Abilities", menuX + 10, lineY, 16, textColor); lineY += lineH;
        DrawText("  1: Piercing Shots", menuX + 15, lineY, 14, {150, 150, 150, 255}); lineY += lineH;
        DrawText("  2: Bouncing Shots", menuX + 15, lineY, 14, {150, 150, 150, 255}); lineY += lineH;
        DrawText("  3: Explosive Shots", menuX + 15, lineY, 14, {150, 150, 150, 255}); lineY += lineH;
        DrawText("  4: Homing Shots", menuX + 15, lineY, 14, {150, 150, 150, 255}); lineY += lineH;
        DrawText("  5: Chain Lightning", menuX + 15, lineY, 14, {150, 150, 150, 255}); lineY += lineH;
        DrawText("  6: Splitting Shots", menuX + 15, lineY, 14, {150, 150, 150, 255}); lineY += lineH;
        DrawText("  7: Orbit Fire", menuX + 15, lineY, 14, {150, 150, 150, 255}); lineY += lineH;
        DrawText("  8: Rapid Fire", menuX + 15, lineY, 14, {150, 150, 150, 255}); lineY += lineH;
        lineY += 5;
        DrawText("L: Level Up", menuX + 10, lineY, 16, textColor); lineY += lineH;
        DrawText("G: Unlock Gun", menuX + 10, lineY, 16, textColor); lineY += lineH;
        DrawText("T: Unlock Thunder", menuX + 10, lineY, 16, textColor); lineY += lineH;
        DrawText("H: Full Health", menuX + 10, lineY, 16, textColor); lineY += lineH;
        DrawText("K: Kill All Enemies", menuX + 10, lineY, 16, textColor); lineY += lineH;
        DrawText("B: Spawn Boss NOW!", menuX + 10, lineY, 16, GOLD); lineY += lineH;
    } else {
        // Show small hints when TAB is not held
        DrawText("[Hold TAB for cheats]", 10, WINDOW_HEIGHT - 45, 16, Fade(RED, 0.6f));
        DrawText("[F11: Toggle Fullscreen]", 10, WINDOW_HEIGHT - 25, 16, Fade(SKYBLUE, 0.7f));
    }
    //
    
    //
    
    // Top-left panel background
    Color panelBg = {25, 30, 45, 220};
    Color panelBorder = {80, 200, 255, 180};
    DrawRectangle(5, 5, 280, 200, panelBg);
    DrawRectangleLines(5, 5, 280, 200, panelBorder);
    DrawRectangleLines(6, 6, 278, 198, Fade(panelBorder, 0.3f));
    
    // Level and Score with glow
    DrawText(TextFormat("LEVEL %d", player.playerLevel), 15, 15, 40, GOLD);
    DrawText(TextFormat("LEVEL %d", player.playerLevel), 14, 14, 40, Fade(YELLOW, 0.5f)); // Glow
    
    DrawText(TextFormat("SCORE: %d", score), 15, 60, 24, {150, 220, 255, 255});
    DrawText(TextFormat("Kills: %d", enemiesKilled), 15, 88, 20, {100, 200, 220, 255});
    
    // DPS Meter (new!)
    DrawText(TextFormat("DPS: %.0f", currentDPS), 15, 113, 20, {255, 100, 100, 255});
    
    // Coins display with icon
    Color coinColor = {255, 215, 0, 255};
    DrawCircleV({25, 138}, 8, coinColor);
    DrawCircleV({25, 138}, 6, Fade(YELLOW, 0.8f));
    DrawText(TextFormat("x %d", player.coins), 38, 130, 20, coinColor);
    
    // Health bar with modern design
    int healthBarWidth = 260;
    int healthBarHeight = 30;
    int healthBarX = 15;
    int healthBarY = 163;
    float healthPercent = player.health / player.maxHealth;
    
    // Health bar background with border
    DrawRectangle(healthBarX - 2, healthBarY - 2, healthBarWidth + 4, healthBarHeight + 4, panelBorder);
    DrawRectangle(healthBarX, healthBarY, healthBarWidth, healthBarHeight, {15, 15, 25, 255});
    
    // Health fill with gradient
    Color healthColor;
    if (healthPercent > 0.6f) {
        healthColor = {80, 220, 120, 255};  // Green
    } else if (healthPercent > 0.3f) {
        healthColor = {255, 180, 50, 255};  // Orange
    } else {
        healthColor = {255, 80, 80, 255};   // Red
    }
    
    int fillWidth = (int)(healthBarWidth * healthPercent);
    DrawRectangle(healthBarX, healthBarY, fillWidth, healthBarHeight, healthColor);
    DrawRectangle(healthBarX, healthBarY, fillWidth, healthBarHeight / 2, Fade(WHITE, 0.3f)); // Top highlight
    
    // Health text with shadow
    const char* hpText = TextFormat("%.0f / %.0f HP", player.health, player.maxHealth);
    int hpTextWidth = MeasureText(hpText, 20);
    int hpTextX = healthBarX + (healthBarWidth - hpTextWidth) / 2;
    DrawText(hpText, hpTextX + 1, healthBarY + 6, 20, {0, 0, 0, 200}); // Shadow
    DrawText(hpText, hpTextX, healthBarY + 5, 20, WHITE);
    
    // Timer display (top center above EXP bar)
    float timeRemaining = RUN_TIME_LIMIT - runDuration;
    int minutes = (int)(timeRemaining / 60.0f);
    int seconds = (int)timeRemaining % 60;
    const char* timerText = TextFormat("%02d:%02d", minutes, seconds);
    int timerWidth = MeasureText(timerText, 40);
    Color timerColor;
    if (timeRemaining < 60.0f) timerColor = RED;
    else if (timeRemaining < 180.0f) timerColor = ORANGE;
    else timerColor = Color{150, 220, 255, 255};
    DrawText(timerText, WINDOW_WIDTH / 2 - timerWidth / 2 + 2, 7, 40, {0, 0, 0, 150}); // Shadow
    DrawText(timerText, WINDOW_WIDTH / 2 - timerWidth / 2, 5, 40, timerColor);
    
    // BOSS WARNING
    if (currentBoss != nullptr && currentBoss->active) {
        const char* bossName = "???";
        if (currentBoss->type == BOSS_CRUSHER) bossName = "THE CRUSHER";
        else if (currentBoss->type == BOSS_SWARM_LORD) bossName = "SWARM LORD";
        else if (currentBoss->type == BOSS_REAPER) bossName = "THE REAPER";
        
        float pulse = 0.8f + 0.2f * sinf(gameTime * 4.0f);
        int bossTextSize = 50;
        int bossTextWidth = MeasureText(bossName, bossTextSize);
        int bossY = 60;
        
        DrawText(bossName, WINDOW_WIDTH / 2 - bossTextWidth / 2 + 3, bossY + 3, bossTextSize, {0, 0, 0, 180});
        DrawText(bossName, WINDOW_WIDTH / 2 - bossTextWidth / 2, bossY, bossTextSize, Fade(RED, pulse));
    }
    
    // EXP bar panel (top center, moved down)
    int expPanelWidth = 300;
    int expPanelX = (WINDOW_WIDTH - expPanelWidth) / 2;
    
    DrawRectangle(expPanelX - 5, 55, expPanelWidth + 10, 70, panelBg);
    DrawRectangleLines(expPanelX - 5, 55, expPanelWidth + 10, 70, panelBorder);
    
    // EXP text
    const char* expText = TextFormat("%d / %d EXP", player.currentExp, player.expToNextLevel);
    int expTextWidth = MeasureText(expText, 30);
    int expTextX = expPanelX + (expPanelWidth - expTextWidth) / 2;
    
    Color expColor = {100, 200, 255, 255};  // Cyan
    DrawText(expText, expTextX + 2, 67, 30, {0, 0, 0, 150}); // Shadow
    DrawText(expText, expTextX, 65, 30, expColor);
    
    // EXP progress bar
    float expProgress = (float)player.currentExp / (float)player.expToNextLevel;
    int progressBarWidth = expPanelWidth - 20;
    int progressBarX = expPanelX + 5;
    DrawRectangle(progressBarX, 50, progressBarWidth, 18, {15, 15, 25, 255});
    
    // Gradient fill for EXP bar
    int expFillWidth = (int)(progressBarWidth * expProgress);
    DrawRectangle(progressBarX, 50, expFillWidth, 18, expColor);
    DrawRectangle(progressBarX, 50, expFillWidth, 9, Fade(WHITE, 0.3f)); // Top highlight
    DrawRectangleLines(progressBarX - 1, 49, progressBarWidth + 2, 20, panelBorder);
    
    // Stats panel (top right)
    int statsPanelWidth = 200;
    int statsPanelX = WINDOW_WIDTH - statsPanelWidth - 10;
    DrawRectangle(statsPanelX, 5, statsPanelWidth, 90, panelBg);
    DrawRectangleLines(statsPanelX, 5, statsPanelWidth, 90, panelBorder);
    
    DrawText("CONTROLS", statsPanelX + 10, 12, 16, {150, 220, 255, 255});
    DrawText("WASD: Move", statsPanelX + 10, 35, 16, {200, 200, 200, 255});
    DrawText("Auto-Aim: ON", statsPanelX + 10, 55, 16, {100, 255, 150, 255});
    DrawText("Auto-Fire: ON", statsPanelX + 10, 75, 16, {100, 255, 150, 255});
    
    //
    int boxWidth = 220;
    int boxHeight = 110;
    int spacing = 40;
    int totalWidth = boxWidth * 2 + spacing;
    int weaponBoxX = (WINDOW_WIDTH - totalWidth) / 2;
    int boxY = WINDOW_HEIGHT - boxHeight - 15;
    
    // Gun Box (Left) - Modern Brotato style
    int boxX = weaponBoxX;
    Color boxBg = {25, 30, 45, 240};
    
    if (player.hasGun) {
        Weapon& weapon = player.gunWeapon;
        
        // Outer glow
        DrawRectangle(boxX - 3, boxY - 3, boxWidth + 6, boxHeight + 6, Fade(weapon.color, 0.3f));
        
        // Box background with gradient effect
        DrawRectangle(boxX, boxY, boxWidth, boxHeight, boxBg);
        DrawRectangle(boxX, boxY, boxWidth, boxHeight / 3, Fade(weapon.color, 0.15f));
        
        // Border
        DrawRectangleLines(boxX, boxY, boxWidth, boxHeight, weapon.color);
        DrawRectangleLines(boxX + 1, boxY + 1, boxWidth - 2, boxHeight - 2, Fade(weapon.color, 0.5f));
        
        // Top label
        DrawRectangle(boxX, boxY, boxWidth, 25, Fade(weapon.color, 0.4f));
        DrawText("[GUN]", boxX + 8, boxY + 5, 16, WHITE);
        
        // Weapon icon circle with glow
        int iconX = boxX + 35;
        int iconY = boxY + 62;
        DrawCircleV({(float)iconX, (float)iconY}, 32, Fade(weapon.color, 0.3f));
        DrawCircleV({(float)iconX, (float)iconY}, 28, weapon.color);
        DrawCircleV({(float)iconX, (float)iconY}, 24, {15, 15, 25, 255});
        
        // Icon symbol
        const char* iconSymbol = "?";
        if (strcmp(weapon.name, "Pistol") == 0) iconSymbol = "P";
        else if (strcmp(weapon.name, "Shotgun") == 0) iconSymbol = "S";
        else if (strcmp(weapon.name, "Rifle") == 0) iconSymbol = "R";
        else if (strcmp(weapon.name, "SMG") == 0) iconSymbol = "M";
        
        int iconSymWidth = MeasureText(iconSymbol, 30);
        DrawText(iconSymbol, iconX - iconSymWidth / 2 + 1, iconY - 14, 30, {0, 0, 0, 100});
        DrawText(iconSymbol, iconX - iconSymWidth / 2, iconY - 15, 30, weapon.color);
        
        // Weapon stats
        int textX = boxX + 75;
        DrawText(weapon.name, textX, boxY + 32, 20, WHITE);
        
        // Damage
        float finalDamage = weapon.GetDamage();
        DrawText(TextFormat("DMG: %.1f", finalDamage), textX, boxY + 56, 15, {255, 180, 100, 255});
        
        // Fire rate
        float finalFireRate = 1.0f / weapon.GetFireRate();
        DrawText(TextFormat("RoF: %.1f/s", finalFireRate), textX, boxY + 74, 15, {100, 200, 255, 255});
        
        // Upgrade indicator
        int totalUpgrades = weapon.damageUpgrade + weapon.fireRateUpgrade;
        if (totalUpgrades > 0) {
            DrawText(TextFormat("+%d", totalUpgrades), boxX + boxWidth - 35, boxY + 5, 18, GOLD);
        }
        
        // Cooldown bar at bottom
        float cooldownPercent = fminf(weapon.shootTimer / weapon.GetFireRate(), 1.0f);
        int cdBarWidth = boxWidth - 10;
        int cdBarX = boxX + 5;
        int cdBarY = boxY + boxHeight - 10;
        DrawRectangle(cdBarX, cdBarY, cdBarWidth, 6, {15, 15, 25, 255});
        Color cdColor = cooldownPercent >= 1.0f ? Color{100, 255, 150, 255} : weapon.color;
        DrawRectangle(cdBarX, cdBarY, (int)(cdBarWidth * cooldownPercent), 6, cdColor);
        DrawRectangleLines(cdBarX - 1, cdBarY - 1, cdBarWidth + 2, 8, Fade(weapon.color, 0.5f));
    } else {
        // Empty gun slot
        DrawRectangle(boxX, boxY, boxWidth, boxHeight, boxBg);
        DrawRectangleLines(boxX, boxY, boxWidth, boxHeight, {80, 80, 100, 255});
        DrawRectangle(boxX, boxY, boxWidth, 25, {40, 45, 60, 255});
        DrawText("[GUN]", boxX + 8, boxY + 5, 16, {120, 120, 140, 255});
        DrawText("No Weapon", boxX + 55, boxY + 55, 20, {100, 100, 120, 255});
    }
    
    // Magic Box (Right) - Modern Brotato style
    boxX = startX + boxWidth + spacing;
    if (player.hasMagic) {
        Color magicColor = {180, 100, 255, 255};  // Purple
        
        // Outer glow
        DrawRectangle(boxX - 3, boxY - 3, boxWidth + 6, boxHeight + 6, Fade(magicColor, 0.3f));
        
        // Box background
        DrawRectangle(boxX, boxY, boxWidth, boxHeight, boxBg);
        DrawRectangle(boxX, boxY, boxWidth, boxHeight / 3, Fade(magicColor, 0.15f));
        
        // Border
        DrawRectangleLines(boxX, boxY, boxWidth, boxHeight, magicColor);
        DrawRectangleLines(boxX + 1, boxY + 1, boxWidth - 2, boxHeight - 2, Fade(magicColor, 0.5f));
        
        // Top label
        DrawRectangle(boxX, boxY, boxWidth, 25, Fade(magicColor, 0.4f));
        DrawText("[MAGIC]", boxX + 8, boxY + 5, 16, WHITE);
        
        // Magic icon with orbits animation
        int iconX = boxX + 35;
        int iconY = boxY + 62;
        float orbitRot = fmodf(gameTime * 180.0f, 360.0f);
        
        // Draw orbiting circles miniature
        for (int i = 0; i < 2; i++) {
            float angle = (orbitRot + i * 180.0f) * DEG2RAD;
            int orbitX = iconX + (int)(cosf(angle) * 18);
            int orbitY = iconY + (int)(sinf(angle) * 18);
            DrawCircleV({(float)orbitX, (float)orbitY}, 6, Fade(magicColor, 0.5f));
            DrawCircleV({(float)orbitX, (float)orbitY}, 4, magicColor);
        }
        
        // Center icon
        DrawCircleV({(float)iconX, (float)iconY}, 12, Fade(magicColor, 0.6f));
        DrawCircleV({(float)iconX, (float)iconY}, 8, magicColor);
        DrawCircleV({(float)iconX, (float)iconY}, 4, WHITE);
        
        // Magic stats
        int textX = boxX + 75;
        DrawText("Orbits", textX, boxY + 32, 20, WHITE);
        
        // Level
        DrawText(TextFormat("Level: %d", player.magicLevel), textX, boxY + 56, 15, magicColor);
        
        // Damage
        int magicDamage = 2 * player.magicLevel;
        DrawText(TextFormat("DMG: %d", magicDamage), textX, boxY + 74, 15, {255, 180, 100, 255});
        
        // Upgrade indicator
        if (player.magicLevel > 1) {
            DrawText(TextFormat("+%d", player.magicLevel - 1), boxX + boxWidth - 35, boxY + 5, 18, GOLD);
        }
        
        // Active indicator
        DrawRectangle(boxX + 5, boxY + boxHeight - 10, boxWidth - 10, 6, {15, 15, 25, 255});
        DrawRectangle(boxX + 5, boxY + boxHeight - 10, boxWidth - 10, 6, Fade(magicColor, 0.8f));
        DrawText("ACTIVE", boxX + boxWidth / 2 - 25, boxY + boxHeight - 11, 12, WHITE);
    } else {
        // Locked magic slot
        DrawRectangle(boxX, boxY, boxWidth, boxHeight, boxBg);
        DrawRectangleLines(boxX, boxY, boxWidth, boxHeight, {80, 80, 100, 255});
        DrawRectangle(boxX, boxY, boxWidth, 25, {40, 45, 60, 255});
        DrawText("[MAGIC]", boxX + 8, boxY + 5, 16, {120, 120, 140, 255});
        
        // Lock icon
        int lockX = boxX + 35;
        int lockY = boxY + 62;
        DrawRectangle(lockX - 8, lockY + 2, 16, 12, {100, 100, 120, 255});
        DrawCircleLinesV({(float)lockX, (float)lockY - 4}, 8, {100, 100, 120, 255});
        DrawCircleLinesV({(float)lockX, (float)lockY - 4}, 10, {80, 80, 100, 255});
        
        DrawText("LOCKED", boxX + 80, boxY + 55, 20, {100, 100, 120, 255});
    }
    
    // Upgrade card selection screen - Brotato Style
    if (showingUpgradeCards) {
        // Dark overlay with vignette
        DrawRectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, {10, 15, 25, 240});
        
        // Title with glow
        const char* titleText = "CHOOSE YOUR UPGRADE!";
        int titleWidth = MeasureText(titleText, 60);
        int titleX = (WINDOW_WIDTH - titleWidth) / 2;
        DrawText(titleText, titleX + 3, 53, 60, {0, 0, 0, 150}); // Shadow
        DrawText(titleText, titleX, 50, 60, {255, 220, 100, 255});
        DrawText(titleText, titleX - 1, 49, 60, Fade(GOLD, 0.5f)); // Glow
        
        // Level complete text
        const char* levelText = TextFormat("LEVEL %d REACHED!", player.playerLevel);
        int levelWidth = MeasureText(levelText, 35);
        int levelX = (WINDOW_WIDTH - levelWidth) / 2;
        DrawText(levelText, levelX + 2, 122, 35, {0, 0, 0, 150}); // Shadow
        DrawText(levelText, levelX, 120, 35, {150, 220, 255, 255});
        
        // Draw 3 upgrade cards - Modern style
        int cardWidth = 240;
        int cardHeight = 320;
        int spacing = 35;
        int totalWidth = cardWidth * 3 + spacing * 2;
        int startX = (WINDOW_WIDTH - totalWidth) / 2;
        int cardY = WINDOW_HEIGHT / 2 - cardHeight / 2 + 30;
        
        for (int i = 0; i < 3; i++) {
            int cardX = startX + i * (cardWidth + spacing);
            bool isHovered = (hoveredCard == i);
            
            Color cardColor = upgradeCards[i].color;
            Color cardBg = {25, 30, 45, 255};
            
            // Hover glow effect
            if (isHovered) {
                DrawRectangle(cardX - 5, cardY - 5, cardWidth + 10, cardHeight + 10, Fade(cardColor, 0.4f));
                DrawRectangle(cardX - 3, cardY - 3, cardWidth + 6, cardHeight + 6, Fade(cardColor, 0.3f));
            }
            
            // Card background
            DrawRectangle(cardX, cardY, cardWidth, cardHeight, cardBg);
            
            // Top colored bar
            DrawRectangle(cardX, cardY, cardWidth, 40, Fade(cardColor, 0.6f));
            DrawRectangle(cardX, cardY, cardWidth, 20, Fade(cardColor, 0.3f));
            
            // Card border
            Color borderColor = isHovered ? cardColor : Color{80, 90, 110, 255};
            int borderThickness = isHovered ? 3 : 2;
            for (int b = 0; b < borderThickness; b++) {
                DrawRectangleLines(cardX - b, cardY - b, cardWidth + b * 2, cardHeight + b * 2, 
                                 isHovered ? Fade(borderColor, 1.0f - b * 0.3f) : borderColor);
            }
            
            // Icon circle with glow
            int iconY = cardY + 90;
            int iconX = cardX + cardWidth / 2;
            
            if (isHovered) {
                DrawCircleV({(float)iconX, (float)iconY}, 52, Fade(cardColor, 0.3f));
            }
            DrawCircleV({(float)iconX, (float)iconY}, 48, Fade(cardColor, 0.8f));
            DrawCircleV({(float)iconX, (float)iconY}, 44, cardBg);
            DrawCircleV({(float)iconX, (float)iconY}, 40, cardColor);
            DrawCircleV({(float)iconX, (float)iconY}, 36, Fade(BLACK, 0.5f));
            
            // Draw icon based on type
            const char* icon = "";
            switch(upgradeCards[i].type) {
                case UPGRADE_GUN_DAMAGE:
                case UPGRADE_MAGIC_DAMAGE:
                    icon = "!"; break;
                case UPGRADE_GUN_FIRERATE:
                    icon = "*"; break;
                case UPGRADE_MAX_HEALTH: icon = "+"; break;
                case UPGRADE_HEAL: icon = "H"; break;
                case UPGRADE_MOVE_SPEED: icon = ">"; break;
                case UPGRADE_MAGIC_UNLOCK: icon = "O"; break;
                case UPGRADE_NEW_GUN_SHOTGUN:
                case UPGRADE_NEW_GUN_RIFLE:
                case UPGRADE_NEW_GUN_SMG:
                    icon = "W"; break;
                default: break;
            }
            int iconWidth = MeasureText(icon, 50);
            DrawText(icon, iconX - iconWidth / 2 + 2, iconY - 23, 50, {0, 0, 0, 100}); // Shadow
            DrawText(icon, iconX - iconWidth / 2, iconY - 25, 50, cardColor);
            
            // Title
            int titleY = cardY + 160;
            int titleW = MeasureText(upgradeCards[i].title, 24);
            DrawText(upgradeCards[i].title, cardX + cardWidth / 2 - titleW / 2 + 1, titleY + 1, 24, {0, 0, 0, 150});
            DrawText(upgradeCards[i].title, cardX + cardWidth / 2 - titleW / 2, titleY, 24, WHITE);
            
            // Description (wrapped)
            int descY = cardY + 200;
            const char* desc = upgradeCards[i].description;
            int descWidth = MeasureText(desc, 18);
            DrawText(desc, cardX + cardWidth / 2 - descWidth / 2, descY, 18, {180, 190, 210, 255});
            
            // Hover instruction with pulsing effect
            if (isHovered) {
                float pulse = 0.8f + 0.2f * sinf(gameTime * 5.0f);
                DrawRectangle(cardX + 10, cardY + cardHeight - 50, cardWidth - 20, 40, Fade(cardColor, 0.3f * pulse));
                
                const char* clickText = "CLICK TO SELECT";
                int clickWidth = MeasureText(clickText, 18);
                DrawText(clickText, cardX + cardWidth / 2 - clickWidth / 2 + 1, cardY + cardHeight - 38, 18, {0, 0, 0, 150});
                DrawText(clickText, cardX + cardWidth / 2 - clickWidth / 2, cardY + cardHeight - 39, 18, Fade(WHITE, pulse));
            }
            
            // Card number badge
            DrawRectangle(cardX + 8, cardY + 8, 30, 30, Fade(cardColor, 0.8f));
            DrawRectangleLines(cardX + 8, cardY + 8, 30, 30, cardColor);
            const char* numText = TextFormat("%d", i + 1);
            int numWidth = MeasureText(numText, 24);
            DrawText(numText, cardX + 23 - numWidth / 2, cardY + 12, 24, WHITE);
        }
    }
    
    // Game over screen - Brotato Style
    if (gameOver) {
        // Dark overlay
        DrawRectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, {10, 15, 25, 250});
        
        // Game Over title with glow
        const char* gameOverText = "GAME OVER!";
        int textWidth = MeasureText(gameOverText, 80);
        int gameOverX = (WINDOW_WIDTH - textWidth) / 2;
        DrawText(gameOverText, gameOverX + 4, WINDOW_HEIGHT / 2 - 124, 80, {0, 0, 0, 180}); // Shadow
        DrawText(gameOverText, gameOverX, WINDOW_HEIGHT / 2 - 120, 80, {255, 80, 80, 255});
        DrawText(gameOverText, gameOverX - 2, WINDOW_HEIGHT / 2 - 122, 80, Fade(RED, 0.5f)); // Glow
        
        // Stats panel
        int panelWidth = 500;
        int panelHeight = 200;
        int panelX = (WINDOW_WIDTH - panelWidth) / 2;
        int panelY = WINDOW_HEIGHT / 2 - 20;
        
        Color panelBg = {25, 30, 45, 240};
        Color panelBorder = {255, 100, 100, 200};
        
        DrawRectangle(panelX - 3, panelY - 3, panelWidth + 6, panelHeight + 6, Fade(panelBorder, 0.3f));
        DrawRectangle(panelX, panelY, panelWidth, panelHeight, panelBg);
        DrawRectangleLines(panelX, panelY, panelWidth, panelHeight, panelBorder);
        DrawRectangleLines(panelX + 1, panelY + 1, panelWidth - 2, panelHeight - 2, Fade(panelBorder, 0.5f));
        
        // Stats
        int statsY = panelY + 30;
        
        const char* levelText = TextFormat("LEVEL REACHED: %d", player.playerLevel);
        int levelWidth = MeasureText(levelText, 40);
        DrawText(levelText, panelX + (panelWidth - levelWidth) / 2 + 2, statsY + 2, 40, {0, 0, 0, 150});
        DrawText(levelText, panelX + (panelWidth - levelWidth) / 2, statsY, 40, {255, 220, 100, 255});
        
        statsY += 60;
        const char* scoreText = TextFormat("FINAL SCORE: %d", score);
        int scoreWidth = MeasureText(scoreText, 35);
        DrawText(scoreText, panelX + (panelWidth - scoreWidth) / 2 + 2, statsY + 2, 35, {0, 0, 0, 150});
        DrawText(scoreText, panelX + (panelWidth - scoreWidth) / 2, statsY, 35, {150, 220, 255, 255});
        
        statsY += 55;
        const char* killsText = TextFormat("ENEMIES KILLED: %d", enemiesKilled);
        int killsWidth = MeasureText(killsText, 28);
        DrawText(killsText, panelX + (panelWidth - killsWidth) / 2 + 1, statsY + 1, 28, {0, 0, 0, 150});
        DrawText(killsText, panelX + (panelWidth - killsWidth) / 2, statsY, 28, {200, 200, 220, 255});
        
        statsY += 50;
        const char* coinsText = TextFormat("COINS COLLECTED: %d", player.coins);
        int coinsWidth = MeasureText(coinsText, 28);
        DrawText(coinsText, panelX + (panelWidth - coinsWidth) / 2 + 1, statsY + 1, 28, {0, 0, 0, 150});
        DrawText(coinsText, panelX + (panelWidth - coinsWidth) / 2, statsY, 28, {255, 215, 0, 255});
        
        // Restart prompt with pulsing
        float pulse = 0.7f + 0.3f * sinf(gameTime * 4.0f);
        const char* restartText = "PRESS [R] TO RESTART";
        int restartWidth = MeasureText(restartText, 30);
        int restartY = panelY + panelHeight + 50;
        DrawText(restartText, (WINDOW_WIDTH - restartWidth) / 2 + 2, restartY + 2, 30, {0, 0, 0, 150});
        DrawText(restartText, (WINDOW_WIDTH - restartWidth) / 2, restartY, 30, Fade({100, 255, 150, 255}, pulse));
    }
            }  // End of playing state
            break;
        case STATE_GAME_OVER:
            DrawGameOver();
            break;
    }
}

void Game::DrawMainMenu() {
    // Dark background
    ClearBackground({20, 25, 35, 255});
    
    // Title
    const char* title = "SURVIVAL SHOOTER";
    int titleSize = 80;
    int titleWidth = MeasureText(title, titleSize);
    DrawText(title, WINDOW_WIDTH / 2 - titleWidth / 2 + 3, 150 + 3, titleSize, {0, 0, 0, 200});
    DrawText(title, WINDOW_WIDTH / 2 - titleWidth / 2, 150, titleSize, {255, 220, 100, 255});
    
    // Buttons
    Vector2 mousePos = GetMousePosition();
    int buttonWidth = 300;
    int buttonHeight = 60;
    int buttonX = WINDOW_WIDTH / 2 - buttonWidth / 2;
    int startY = WINDOW_HEIGHT / 2 - 100;
    
    // Play button
    bool hoverPlay = (mousePos.x >= buttonX && mousePos.x <= buttonX + buttonWidth &&
                      mousePos.y >= startY && mousePos.y <= startY + buttonHeight);
    Color playColor = hoverPlay ? GREEN : Color{80, 200, 120, 255};
    DrawRectangle(buttonX, startY, buttonWidth, buttonHeight, playColor);
    DrawRectangleLines(buttonX, startY, buttonWidth, buttonHeight, WHITE);
    const char* playText = "PLAY";
    int playWidth = MeasureText(playText, 40);
    DrawText(playText, buttonX + buttonWidth / 2 - playWidth / 2, startY + 10, 40, WHITE);
    
    // Upgrades button (only if unlocked)
    if (g_MetaProgression.hasPlayedOnce) {
        int upgradesY = startY + 80;
        bool hoverUpgrades = (mousePos.x >= buttonX && mousePos.x <= buttonX + buttonWidth &&
                              mousePos.y >= upgradesY && mousePos.y <= upgradesY + buttonHeight);
        Color upgradesColor = hoverUpgrades ? PURPLE : Color{120, 80, 200, 255};
        DrawRectangle(buttonX, upgradesY, buttonWidth, buttonHeight, upgradesColor);
        DrawRectangleLines(buttonX, upgradesY, buttonWidth, buttonHeight, WHITE);
        const char* upgradesText = "UPGRADES";
        int upgradesWidth = MeasureText(upgradesText, 40);
        DrawText(upgradesText, buttonX + buttonWidth / 2 - upgradesWidth / 2, upgradesY + 10, 40, WHITE);
        
        // Show souls
        const char* soulsText = TextFormat("Souls: %d", g_MetaProgression.souls);
        int soulsWidth = MeasureText(soulsText, 30);
        DrawText(soulsText, WINDOW_WIDTH / 2 - soulsWidth / 2, upgradesY + 70, 30, {150, 200, 255, 255});
    }
    
    // Quit button
    int quitY = startY + 160;
    bool hoverQuit = (mousePos.x >= buttonX && mousePos.x <= buttonX + buttonWidth &&
                      mousePos.y >= quitY && mousePos.y <= quitY + buttonHeight);
    Color quitColor = hoverQuit ? RED : Color{200, 80, 80, 255};
    DrawRectangle(buttonX, quitY, buttonWidth, buttonHeight, quitColor);
    DrawRectangleLines(buttonX, quitY, buttonWidth, buttonHeight, WHITE);
    const char* quitText = "QUIT";
    int quitWidth = MeasureText(quitText, 40);
    DrawText(quitText, buttonX + buttonWidth / 2 - quitWidth / 2, quitY + 10, 40, WHITE);
    
    // Stats if played before
    if (g_MetaProgression.hasPlayedOnce) {
        // High Scores Panel
        int panelX = 30;
        int panelY = WINDOW_HEIGHT - 180;
        int panelW = 350;
        int panelH = 150;
        
        DrawRectangle(panelX, panelY, panelW, panelH, {25, 30, 45, 220});
        DrawRectangleLines(panelX, panelY, panelW, panelH, {80, 200, 255, 180});
        
        DrawText("HIGH SCORES", panelX + 10, panelY + 10, 24, {255, 220, 100, 255});
        
        int statY = panelY + 45;
        DrawText(TextFormat("Best Survival: %d:%02d", bestSurvivalTime / 60, bestSurvivalTime % 60), 
                 panelX + 15, statY, 20, {150, 200, 255, 255});
        statY += 28;
        DrawText(TextFormat("Most Kills: %d", bestKillCount), 
                 panelX + 15, statY, 20, {255, 150, 150, 255});
        statY += 28;
        DrawText(TextFormat("Highest Level: %d", bestLevel), 
                 panelX + 15, statY, 20, {150, 255, 150, 255});
        statY += 28;
        DrawText(TextFormat("Total Runs: %d", totalRuns), 
                 panelX + 15, statY, 20, {200, 200, 200, 255});
    }
    
    // Fullscreen hint (bottom right)
    const char* fullscreenHint = isFullscreen ? "[F11: Windowed Mode]" : "[F11: Fullscreen Mode]";
    int hintWidth = MeasureText(fullscreenHint, 18);
    DrawText(fullscreenHint, WINDOW_WIDTH - hintWidth - 15, WINDOW_HEIGHT - 30, 18, Fade(SKYBLUE, 0.7f));
}

void Game::DrawUpgradeShop() {
    // Dark background
    ClearBackground({20, 25, 35, 255});
    
    // Title
    const char* title = "PERMANENT UPGRADES";
    int titleSize = 60;
    int titleWidth = MeasureText(title, titleSize);
    DrawText(title, WINDOW_WIDTH / 2 - titleWidth / 2, 50, titleSize, {255, 220, 100, 255});
    
    // Souls display
    const char* soulsText = TextFormat("Souls: %d", g_MetaProgression.souls);
    DrawText(soulsText, 50, 50, 40, {150, 200, 255, 255});
    
    // Upgrade grid
    Vector2 mousePos = GetMousePosition();
    int upgradeWidth = 350;
    int upgradeHeight = 120;
    int spacing = 20;
    int columns = 3;
    int startX = (WINDOW_WIDTH - (upgradeWidth * columns + spacing * (columns - 1))) / 2;
    int startY = 150;
    
    for (int i = 0; i < META_UPGRADE_COUNT; i++) {
        const MetaUpgrade& info = MetaProgression::GetUpgradeInfo((MetaUpgradeType)i);
        int currentLevel = g_MetaProgression.GetUpgradeLevel((MetaUpgradeType)i);
        int cost = info.GetCost(currentLevel);
        bool canAfford = g_MetaProgression.CanAfford((MetaUpgradeType)i);
        bool maxed = currentLevel >= info.maxLevel;
        
        int row = i / columns;
        int col = i % columns;
        int x = startX + col * (upgradeWidth + spacing);
        int y = startY + row * (upgradeHeight + spacing);
        
        bool hovered = (mousePos.x >= x && mousePos.x <= x + upgradeWidth &&
                        mousePos.y >= y && mousePos.y <= y + upgradeHeight);
        
        // Background
        Color bgColor;
        if (maxed) {
            bgColor = DARKGRAY;
        } else if (canAfford) {
            bgColor = hovered ? DARKPURPLE : Color{60, 40, 100, 255};
        } else {
            bgColor = Color{40, 40, 40, 255};
        }
        DrawRectangle(x, y, upgradeWidth, upgradeHeight, bgColor);
        DrawRectangleLines(x, y, upgradeWidth, upgradeHeight, hovered ? GOLD : WHITE);
        
        // Name
        DrawText(info.name, x + 10, y + 10, 24, WHITE);
        
        // Level
        const char* levelText = TextFormat("Level %d/%d", currentLevel, info.maxLevel);
        DrawText(levelText, x + 10, y + 40, 18, LIGHTGRAY);
        
        // Description
        const char* desc = TextFormat("%s per level", info.description);
        DrawText(desc, x + 10, y + 65, 16, LIGHTGRAY);
        
        // Cost
        if (!maxed) {
            const char* costText = TextFormat("Cost: %d souls", cost);
            Color costColor = canAfford ? GREEN : RED;
            DrawText(costText, x + 10, y + 90, 20, costColor);
        } else {
            DrawText("MAX LEVEL", x + 10, y + 90, 20, GOLD);
        }
    }
    
    // Back button
    int backButtonY = WINDOW_HEIGHT - 100;
    int backButtonWidth = 200;
    int backButtonX = WINDOW_WIDTH / 2 - backButtonWidth / 2;
    bool hoverBack = (mousePos.x >= backButtonX && mousePos.x <= backButtonX + backButtonWidth &&
                      mousePos.y >= backButtonY && mousePos.y <= backButtonY + 50);
    Color backColor = hoverBack ? Color{120, 120, 200, 255} : Color{80, 80, 150, 255};
    DrawRectangle(backButtonX, backButtonY, backButtonWidth, 50, backColor);
    DrawRectangleLines(backButtonX, backButtonY, backButtonWidth, 50, WHITE);
    const char* backText = "BACK";
    int backWidth = MeasureText(backText, 30);
    DrawText(backText, backButtonX + backButtonWidth / 2 - backWidth / 2, backButtonY + 10, 30, WHITE);
}

void Game::DrawGameOver() {
    // Reuse existing game over screen but update text
    ClearBackground({20, 25, 35, 255});
    
    // Title (VICTORY or GAME OVER)
    const char* titleText = victory ? "VICTORY!" : "GAME OVER";
    Color titleColor = victory ? GREEN : RED;
    int titleSize = 80;
    int titleWidth = MeasureText(titleText, titleSize);
    DrawText(titleText, WINDOW_WIDTH / 2 - titleWidth / 2 + 3, 150 + 3, titleSize, {0, 0, 0, 200});
    DrawText(titleText, WINDOW_WIDTH / 2 - titleWidth / 2, 150, titleSize, titleColor);
    
    if (victory) {
        const char* subText = "You survived 15 minutes!";
        int subWidth = MeasureText(subText, 30);
        DrawText(subText, WINDOW_WIDTH / 2 - subWidth / 2, 240, 30, {100, 255, 100, 255});
    }
    
    // Stats panel
    int panelWidth = 600;
    int panelHeight = 400;
    int panelX = WINDOW_WIDTH / 2 - panelWidth / 2;
    int panelY = 300;
    
    DrawRectangle(panelX, panelY, panelWidth, panelHeight, {25, 30, 45, 220});
    DrawRectangleLines(panelX, panelY, panelWidth, panelHeight, {80, 200, 255, 180});
    
    int statsY = panelY + 50;
    
    // Level
    const char* levelText = TextFormat("Level Reached: %d", player.playerLevel);
    int levelWidth = MeasureText(levelText, 40);
    DrawText(levelText, panelX + (panelWidth - levelWidth) / 2, statsY, 40, {255, 220, 100, 255});
    
    statsY += 60;
    
    // Kills
    const char* killsText = TextFormat("Enemies Killed: %d", enemiesKilled);
    int killsWidth = MeasureText(killsText, 28);
    DrawText(killsText, panelX + (panelWidth - killsWidth) / 2, statsY, 28, {200, 200, 220, 255});
    
    statsY += 50;
    
    // Coins
    const char* coinsText = TextFormat("Coins: %d", player.coins);
    int coinsWidth = MeasureText(coinsText, 28);
    DrawText(coinsText, panelX + (panelWidth - coinsWidth) / 2, statsY, 28, {255, 215, 0, 255});
    
    statsY += 50;
    
    // Souls earned
    const char* soulsText = TextFormat("Souls Earned: %d", soulsThisRun);
    int soulsWidth = MeasureText(soulsText, 32);
    DrawText(soulsText, panelX + (panelWidth - soulsWidth) / 2, statsY, 32, {150, 200, 255, 255});
    
    statsY += 80;
    
    // Return prompt
    float pulse = 0.7f + 0.3f * sinf(GetTime() * 4.0f);
    const char* returnText = "PRESS [R] TO RETURN TO MENU";
    int returnWidth = MeasureText(returnText, 30);
    DrawText(returnText, (WINDOW_WIDTH - returnWidth) / 2, statsY, 30, Fade({100, 255, 150, 255}, pulse));
}

void Game::DrawPaused() {
    // Draw the game in background (dimmed)
    ClearBackground({20, 25, 35, 255});
    
    // Semi-transparent overlay
    DrawRectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, Fade(BLACK, 0.7f));
    
    // PAUSED title
    const char* pausedText = "PAUSED";
    int titleSize = 80;
    int titleWidth = MeasureText(pausedText, titleSize);
    DrawText(pausedText, WINDOW_WIDTH / 2 - titleWidth / 2 + 3, 200 + 3, titleSize, {0, 0, 0, 200});
    DrawText(pausedText, WINDOW_WIDTH / 2 - titleWidth / 2, 200, titleSize, {100, 200, 255, 255});
    
    // Instructions
    int y = 350;
    const char* resumeText = "Press [ESC] or [P] to Resume";
    int resumeWidth = MeasureText(resumeText, 35);
    DrawText(resumeText, WINDOW_WIDTH / 2 - resumeWidth / 2, y, 35, WHITE);
    
    y += 60;
    const char* quitText = "Press [Q] to Quit to Menu";
    int quitWidth = MeasureText(quitText, 35);
    DrawText(quitText, WINDOW_WIDTH / 2 - quitWidth / 2, y, 35, LIGHTGRAY);
    
    // Show current stats
    y += 100;
    const char* statsTitle = "Current Run:";
    int statsTitleWidth = MeasureText(statsTitle, 30);
    DrawText(statsTitle, WINDOW_WIDTH / 2 - statsTitleWidth / 2, y, 30, {255, 220, 100, 255});
    
    y += 50;
    const char* levelText = TextFormat("Level: %d", player.playerLevel);
    DrawText(levelText, WINDOW_WIDTH / 2 - 100, y, 25, LIGHTGRAY);
    
    y += 35;
    const char* killsText = TextFormat("Kills: %d", enemiesKilled);
    DrawText(killsText, WINDOW_WIDTH / 2 - 100, y, 25, LIGHTGRAY);
    
    y += 35;
    const char* healthText = TextFormat("HP: %.0f/%.0f", player.health, player.maxHealth);
    DrawText(healthText, WINDOW_WIDTH / 2 - 100, y, 25, LIGHTGRAY);
    
    // Fullscreen hint (bottom right)
    const char* fullscreenHint = isFullscreen ? "[F11: Windowed Mode]" : "[F11: Fullscreen Mode]";
    int hintWidth = MeasureText(fullscreenHint, 18);
    DrawText(fullscreenHint, WINDOW_WIDTH - hintWidth - 15, WINDOW_HEIGHT - 30, 18, Fade(SKYBLUE, 0.7f));
}

