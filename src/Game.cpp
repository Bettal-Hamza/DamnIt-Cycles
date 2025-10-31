#include "../include/Game.h"
#include "../include/MetaProgression.h"
#include <algorithm>
#include <cstdio>
#include <cstring>

void Game::GenerateUpgradeCards() {
    // Dynamically generate upgrade options based on player state
    std::vector<UpgradeType> availableUpgrades;
    
    // Gun upgrades (only if player has gun and not maxed)
    if (player.hasGun) {
        if (player.gunWeapon.damageUpgrade < MAX_UPGRADE_LEVEL)
            availableUpgrades.push_back(UPGRADE_GUN_DAMAGE);
        if (player.gunWeapon.fireRateUpgrade < MAX_UPGRADE_LEVEL)
            availableUpgrades.push_back(UPGRADE_GUN_FIRERATE);
    }
    
    // Magic upgrades
    if (!player.hasMagic) {
        availableUpgrades.push_back(UPGRADE_MAGIC_UNLOCK);
    } else if (player.magicLevel < MAX_UPGRADE_LEVEL) {
        availableUpgrades.push_back(UPGRADE_MAGIC_DAMAGE);
    }
    
    // Thunder upgrades
    if (!player.hasThunder) {
        availableUpgrades.push_back(UPGRADE_THUNDER_UNLOCK);
    } else if (player.thunderLevel < MAX_UPGRADE_LEVEL) {
        availableUpgrades.push_back(UPGRADE_THUNDER_DAMAGE);
    }
    
    // Tornado upgrades
    if (!player.hasTornado) {
        availableUpgrades.push_back(UPGRADE_TORNADO_UNLOCK);
    } else if (player.tornadoLevel < MAX_UPGRADE_LEVEL) {
        availableUpgrades.push_back(UPGRADE_TORNADO_DAMAGE);
    }
    
    // Always available upgrades
    availableUpgrades.push_back(UPGRADE_MAX_HEALTH);
    availableUpgrades.push_back(UPGRADE_HEAL);
    if (player.speedUpgrade < MAX_UPGRADE_LEVEL)
        availableUpgrades.push_back(UPGRADE_MOVE_SPEED);
    
    // New stat upgrades
    if (player.critChanceBonus < 30)
        availableUpgrades.push_back(UPGRADE_CRIT_CHANCE);
    if (player.pickupRangeBonus < 150)
        availableUpgrades.push_back(UPGRADE_PICKUP_RANGE);
    if (player.extraProjectiles < 3)
        availableUpgrades.push_back(UPGRADE_PROJ_COUNT);
    
    // NEW UPGRADE TYPES (Always available with limits)
    if (player.lifestealPercent < 50.0f)
        availableUpgrades.push_back(UPGRADE_LIFESTEAL);
    if (player.armorPercent < 80.0f)
        availableUpgrades.push_back(UPGRADE_ARMOR);
    if (player.dodgeChance < 40.0f)
        availableUpgrades.push_back(UPGRADE_DODGE_CHANCE);
    if (player.dashCooldownReduction < 75.0f)
        availableUpgrades.push_back(UPGRADE_DASH_COOLDOWN);
    
    availableUpgrades.push_back(UPGRADE_PROJECTILE_SIZE);
    availableUpgrades.push_back(UPGRADE_AOE_RADIUS);
    availableUpgrades.push_back(UPGRADE_VAMPIRISM);
    
    if (player.thornsPercent < 100.0f)
        availableUpgrades.push_back(UPGRADE_THORNS);
    
    availableUpgrades.push_back(UPGRADE_SHIELD_REGEN);
    availableUpgrades.push_back(UPGRADE_CRITICAL_DAMAGE);
    availableUpgrades.push_back(UPGRADE_LUCKY_COINS);
    availableUpgrades.push_back(UPGRADE_DOUBLE_XP);
    availableUpgrades.push_back(UPGRADE_INVULNERABLE_TIME);
    
    // New gun drops (available from start!)
    availableUpgrades.push_back(UPGRADE_NEW_GUN_SHOTGUN);
    availableUpgrades.push_back(UPGRADE_NEW_GUN_RIFLE);
    availableUpgrades.push_back(UPGRADE_NEW_GUN_SMG);
    
    //
    #if 0
    // Cast abilities (J Key)
    availableUpgrades.push_back(UPGRADE_CAST_ZEUS_BOLT);
    availableUpgrades.push_back(UPGRADE_CAST_BLADE_RIFT);
    availableUpgrades.push_back(UPGRADE_CAST_SEEKING_ARROW);
    availableUpgrades.push_back(UPGRADE_CAST_FROST_BLAST);
    
    // Call abilities (K Key)
    availableUpgrades.push_back(UPGRADE_CALL_HEAVENS_WRATH);
    availableUpgrades.push_back(UPGRADE_CALL_DOOM_STRIKE);
    availableUpgrades.push_back(UPGRADE_CALL_ARTEMIS_VOLLEY);
    availableUpgrades.push_back(UPGRADE_CALL_GLACIAL_FIELD);
    #endif
    
    //
    std::vector<UpgradeType> epicUpgrades;
    
    if (player.hasGun) {
        if (!player.hasPiercingShots) epicUpgrades.push_back(UPGRADE_PIERCING_SHOTS);
        if (!player.hasBouncingShots) epicUpgrades.push_back(UPGRADE_BOUNCING_SHOTS);
        if (!player.hasExplosiveShots) epicUpgrades.push_back(UPGRADE_EXPLOSIVE_SHOTS);
        if (!player.hasHomingShots) epicUpgrades.push_back(UPGRADE_HOMING_SHOTS);
        if (!player.hasSplittingShots) epicUpgrades.push_back(UPGRADE_SPLITTING_SHOTS);
        if (!player.hasRapidFire) epicUpgrades.push_back(UPGRADE_RAPID_FIRE);
    }
    
    if (player.hasThunder && !player.hasChainLightning) {
        epicUpgrades.push_back(UPGRADE_CHAIN_LIGHTNING);
    }
    
    if (player.hasMagic && !player.hasOrbitFire) {
        epicUpgrades.push_back(UPGRADE_ORBIT_FIRE);
    }
    
    // Static buffers to prevent TextFormat conflicts
    static char titleBuffer[3][64];
    static char descBuffer[3][64];
    
    // Select 3 random unique upgrades
    for (int i = 0; i < 3; i++) {
        UpgradeType selectedType;
        
        // 60% chance for epic upgrade (if available and level 3+)
        bool tryEpic = !epicUpgrades.empty() && GetRandomValue(1, 100) <= 60;
        
        if (tryEpic) {
            // Select from epic upgrades
            int randomIndex = GetRandomValue(0, epicUpgrades.size() - 1);
            selectedType = epicUpgrades[randomIndex];
            epicUpgrades.erase(epicUpgrades.begin() + randomIndex);  // Remove so no duplicates
        } else if (!availableUpgrades.empty()) {
            // Select from normal upgrades
            int randomIndex = GetRandomValue(0, availableUpgrades.size() - 1);
            selectedType = availableUpgrades[randomIndex];
            availableUpgrades.erase(availableUpgrades.begin() + randomIndex);
        } else {
            // No more upgrades available
            break;
        }
        
        upgradeCards[i].type = selectedType;
        upgradeCards[i].color = RED;
        
        // Set title and description based on type
        switch(selectedType) {
            case UPGRADE_GUN_DAMAGE:
                snprintf(titleBuffer[i], 64, "%s: +Damage", player.gunWeapon.name);
                snprintf(descBuffer[i], 64, "+1 Damage");
                upgradeCards[i].title = titleBuffer[i];
                upgradeCards[i].description = descBuffer[i];
                upgradeCards[i].color = player.gunWeapon.color;
                break;
            case UPGRADE_GUN_FIRERATE:
                snprintf(titleBuffer[i], 64, "%s: +Fire Rate", player.gunWeapon.name);
                snprintf(descBuffer[i], 64, "+12%% Faster");
                upgradeCards[i].title = titleBuffer[i];
                upgradeCards[i].description = descBuffer[i];
                upgradeCards[i].color = player.gunWeapon.color;
                break;
            case UPGRADE_MAGIC_UNLOCK:
                upgradeCards[i].title = "UNLOCK: Orbits!";
                upgradeCards[i].description = "Magic spinning orbiters!";
                upgradeCards[i].color = PURPLE;
                break;
            case UPGRADE_MAGIC_DAMAGE:
                snprintf(titleBuffer[i], 64, "Orbits: +Damage (Lv%d)", player.magicLevel + 1);
                snprintf(descBuffer[i], 64, "Stronger magic!");
                upgradeCards[i].title = titleBuffer[i];
                upgradeCards[i].description = descBuffer[i];
                upgradeCards[i].color = PURPLE;
                break;
            case UPGRADE_THUNDER_UNLOCK:
                upgradeCards[i].title = "UNLOCK: Thunder!";
                upgradeCards[i].description = "Lightning strikes!";
                upgradeCards[i].color = YELLOW;
                break;
            case UPGRADE_THUNDER_DAMAGE:
                snprintf(titleBuffer[i], 64, "Thunder: +Power (Lv%d)", player.thunderLevel + 1);
                snprintf(descBuffer[i], 64, "Stronger lightning!");
                upgradeCards[i].title = titleBuffer[i];
                upgradeCards[i].description = descBuffer[i];
                upgradeCards[i].color = YELLOW;
                break;
            case UPGRADE_TORNADO_UNLOCK:
                upgradeCards[i].title = "UNLOCK: Tornado!";
                upgradeCards[i].description = "Spinning winds!";
                upgradeCards[i].color = SKYBLUE;
                break;
            case UPGRADE_TORNADO_DAMAGE:
                snprintf(titleBuffer[i], 64, "Tornado: +Power (Lv%d)", player.tornadoLevel + 1);
                snprintf(descBuffer[i], 64, "Stronger tornadoes!");
                upgradeCards[i].title = titleBuffer[i];
                upgradeCards[i].description = descBuffer[i];
                upgradeCards[i].color = SKYBLUE;
                break;
            case UPGRADE_MAX_HEALTH:
                upgradeCards[i].title = "Max Health";
                upgradeCards[i].description = "+20 Max HP";
                upgradeCards[i].color = DARKPURPLE;
                break;
            case UPGRADE_HEAL:
                upgradeCards[i].title = "Instant Heal";
                upgradeCards[i].description = "+50 HP Now!";
                upgradeCards[i].color = GREEN;
                break;
            case UPGRADE_MOVE_SPEED:
                upgradeCards[i].title = "Move Speed";
                upgradeCards[i].description = "+20% Faster";
                upgradeCards[i].color = SKYBLUE;
                break;
            case UPGRADE_NEW_GUN_SHOTGUN:
                upgradeCards[i].title = "NEW: Shotgun!";
                upgradeCards[i].description = "Spread shot power!";
                upgradeCards[i].color = ORANGE;
                break;
            case UPGRADE_NEW_GUN_RIFLE:
                upgradeCards[i].title = "NEW: Rifle!";
                upgradeCards[i].description = "High damage precision!";
                upgradeCards[i].color = GREEN;
                break;
            case UPGRADE_NEW_GUN_SMG:
                upgradeCards[i].title = "NEW: SMG!";
                upgradeCards[i].description = "Rapid fire madness!";
                upgradeCards[i].color = PURPLE;
                break;
            case UPGRADE_CRIT_CHANCE:
                upgradeCards[i].title = "Critical Chance";
                upgradeCards[i].description = "+5% Crit Chance";
                upgradeCards[i].color = GOLD;
                break;
            case UPGRADE_PICKUP_RANGE:
                upgradeCards[i].title = "Pickup Range";
                upgradeCards[i].description = "+30% Range";
                upgradeCards[i].color = SKYBLUE;
                break;
            case UPGRADE_PROJ_COUNT:
                upgradeCards[i].title = "Multishot";
                upgradeCards[i].description = "+1 Projectile";
                upgradeCards[i].color = ORANGE;
                break;
                
            //
            case UPGRADE_PIERCING_SHOTS:
                upgradeCards[i].title = "[EPIC] Piercing Shots";
                upgradeCards[i].description = "Bullets pierce enemies!";
                upgradeCards[i].color = PURPLE;
                break;
            case UPGRADE_BOUNCING_SHOTS:
                upgradeCards[i].title = "[EPIC] Bouncing Shots";
                upgradeCards[i].description = "Bullets bounce to enemies!";
                upgradeCards[i].color = PURPLE;
                break;
            case UPGRADE_EXPLOSIVE_SHOTS:
                upgradeCards[i].title = "[EPIC] Explosive Shots";
                upgradeCards[i].description = "Bullets explode on impact!";
                upgradeCards[i].color = ORANGE;
                break;
            case UPGRADE_HOMING_SHOTS:
                upgradeCards[i].title = "[EPIC] Homing Shots";
                upgradeCards[i].description = "Bullets seek enemies!";
                upgradeCards[i].color = SKYBLUE;
                break;
            case UPGRADE_CHAIN_LIGHTNING:
                upgradeCards[i].title = "[EPIC] Chain Lightning";
                upgradeCards[i].description = "Thunder chains enemies!";
                upgradeCards[i].color = GOLD;
                break;
            case UPGRADE_SPLITTING_SHOTS:
                upgradeCards[i].title = "[EPIC] Splitting Shots";
                upgradeCards[i].description = "Bullets split into 3!";
                upgradeCards[i].color = PURPLE;
                break;
            case UPGRADE_ORBIT_FIRE:
                upgradeCards[i].title = "[EPIC] Orbit Fire";
                upgradeCards[i].description = "Orbits leave fire trail!";
                upgradeCards[i].color = ORANGE;
                break;
            case UPGRADE_RAPID_FIRE:
                upgradeCards[i].title = "[EPIC] Rapid Fire";
                upgradeCards[i].description = "+100% Fire Rate!";
                upgradeCards[i].color = RED;
                break;
                
            //
            case UPGRADE_LIFESTEAL:
                upgradeCards[i].title = "Lifesteal";
                upgradeCards[i].description = "+10% Lifesteal";
                upgradeCards[i].color = RED;
                break;
            case UPGRADE_ARMOR:
                upgradeCards[i].title = "Armor Plating";
                upgradeCards[i].description = "+20% Damage Reduction";
                upgradeCards[i].color = GRAY;
                break;
            case UPGRADE_DODGE_CHANCE:
                upgradeCards[i].title = "Evasion";
                upgradeCards[i].description = "+10% Dodge Chance";
                upgradeCards[i].color = SKYBLUE;
                break;
            case UPGRADE_DASH_COOLDOWN:
                upgradeCards[i].title = "Quick Recovery";
                upgradeCards[i].description = "-25% Dash Cooldown";
                upgradeCards[i].color = BLUE;
                break;
            case UPGRADE_PROJECTILE_SIZE:
                upgradeCards[i].title = "Bigger Bullets";
                upgradeCards[i].description = "+30% Projectile Size";
                upgradeCards[i].color = ORANGE;
                break;
            case UPGRADE_AOE_RADIUS:
                upgradeCards[i].title = "Blast Radius";
                upgradeCards[i].description = "+30% Explosion Size";
                upgradeCards[i].color = RED;
                break;
            case UPGRADE_VAMPIRISM:
                upgradeCards[i].title = "Vampirism";
                upgradeCards[i].description = "+1 HP Per Kill";
                upgradeCards[i].color = MAROON;
                break;
            case UPGRADE_THORNS:
                upgradeCards[i].title = "Thorns";
                upgradeCards[i].description = "+20% Damage Reflect";
                upgradeCards[i].color = DARKPURPLE;
                break;
            case UPGRADE_SHIELD_REGEN:
                upgradeCards[i].title = "Regeneration";
                upgradeCards[i].description = "+1 HP/Second";
                upgradeCards[i].color = GREEN;
                break;
            case UPGRADE_CRITICAL_DAMAGE:
                upgradeCards[i].title = "Critical Power";
                upgradeCards[i].description = "+50% Crit Damage";
                upgradeCards[i].color = GOLD;
                break;
            case UPGRADE_LUCKY_COINS:
                upgradeCards[i].title = "Lucky Charm";
                upgradeCards[i].description = "+50% Coin Drops";
                upgradeCards[i].color = YELLOW;
                break;
            case UPGRADE_DOUBLE_XP:
                upgradeCards[i].title = "Experience Boost";
                upgradeCards[i].description = "+25% XP Gain";
                upgradeCards[i].color = SKYBLUE;
                break;
            case UPGRADE_INVULNERABLE_TIME:
                upgradeCards[i].title = "Iron Skin";
                upgradeCards[i].description = "+0.5s Invulnerability";
                upgradeCards[i].color = GRAY;
                break;
                
            //
            #if 0
            case UPGRADE_CAST_ZEUS_BOLT:
                upgradeCards[i].title = "[ZEUS] Lightning Bolt";
                upgradeCards[i].description = "J: Chain lightning (3 hits)";
                upgradeCards[i].color = GOLD;
                break;
            case UPGRADE_CAST_BLADE_RIFT:
                upgradeCards[i].title = "[ARES] Blade Rift";
                upgradeCards[i].description = "J: Spinning blade field";
                upgradeCards[i].color = RED;
                break;
            case UPGRADE_CAST_SEEKING_ARROW:
                upgradeCards[i].title = "[ARTEMIS] Seeking Arrow";
                upgradeCards[i].description = "J: Homing crit arrow";
                upgradeCards[i].color = GREEN;
                break;
            case UPGRADE_CAST_FROST_BLAST:
                upgradeCards[i].title = "[DEMETER] Frost Blast";
                upgradeCards[i].description = "J: Ice explosion + slow";
                upgradeCards[i].color = SKYBLUE;
                break;
                
            //
            case UPGRADE_CALL_HEAVENS_WRATH:
                upgradeCards[i].title = "[ZEUS] Heaven's Wrath";
                upgradeCards[i].description = "K: Lightning strikes (×5)";
                upgradeCards[i].color = GOLD;
                break;
            case UPGRADE_CALL_DOOM_STRIKE:
                upgradeCards[i].title = "[ARES] Doom Strike";
                upgradeCards[i].description = "K: Mark all with Doom";
                upgradeCards[i].color = RED;
                break;
            case UPGRADE_CALL_ARTEMIS_VOLLEY:
                upgradeCards[i].title = "[ARTEMIS] Arrow Volley";
                upgradeCards[i].description = "K: Rain of arrows (×15)";
                upgradeCards[i].color = GREEN;
                break;
            case UPGRADE_CALL_GLACIAL_FIELD:
                upgradeCards[i].title = "[DEMETER] Glacial Field";
                upgradeCards[i].description = "K: Freeze time (3s)";
                upgradeCards[i].color = SKYBLUE;
                break;
            #endif  // End god abilities
            default:
                upgradeCards[i].title = "Unknown";
                upgradeCards[i].description = "???";
                break;
        }
        // No need to remove from list anymore - already handled above
    }
}

void Game::Init() {
    // Load meta progression
    g_MetaProgression.Load();
    
    // Load high scores
    LoadHighScores();
    
    // Load audio
    LoadAudio();
    
    // Initialize display settings (start in windowed mode)
    isFullscreen = false;
    windowedWidth = 1920;
    windowedHeight = 1080;
    
    // Determine initial state
    if (!g_MetaProgression.hasPlayedOnce) {
        // First time playing - start directly
        currentState = STATE_PLAYING;
        StartNewRun();
    } else {
        // Show main menu
        currentState = STATE_MAIN_MENU;
    }
    
    hoveredUpgrade = -1;
}

void Game::StartNewRun() {
    totalRuns++;  // Increment run counter
    
    player.Init();
    bullets.clear();
    enemies.clear();
    enemyProjectiles.clear();
    damageNumbers.clear();
    expOrbs.clear();
    lightnings.clear();
    tornadoes.clear();
    particles.clear();
    bossProjectiles.clear();
    fireTrails.clear();
    zeusBolts.clear();
    bladeRifts.clear();
    seekingArrows.clear();
    frostBlasts.clear();
    
    // Initialize camera for huge open world
    worldCamera.target = player.position;
    worldCamera.offset = {WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT / 2.0f};
    worldCamera.rotation = 0.0f;
    worldCamera.zoom = 1.0f;
    
    // Boss system init
    currentBoss = nullptr;
    for (int i = 0; i < 3; i++) {
        bossSpawned[i] = false;
        bossDefeated[i] = false;
    }
    
    spawnTimer = 0.0f;
    spawnInterval = 0.8f;
    
    // Smart spawning system initialization
    currentEnemyCount = 0;
    baseMaxEnemies = 30;                          // Start lower - 30 base cap (was 50)
    maxEnemies = baseMaxEnemies;
    spawnWaveTimer = 0.0f;
    spawnWaveCooldown = 5.0f;                     // 5 seconds between waves initially (was 2)
    enemiesPerWave = 1;                           // Start with 1 enemy per wave (was 3)
    difficultyMultiplier = 1.0f;
    
    gameTime = 0.0f;
    runDuration = 0.0f;
    victory = false;
    score = 0;
    enemiesKilled = 0;
    totalDamageDealt = 0.0f;
    dpsWindow = 0.0f;
    currentDPS = 0.0f;
    soulsThisRun = 0;
    gameOver = false;
    showingUpgradeCards = false;
    hoveredCard = -1;
    screenShake = 0.0f;
    shakeDecay = 5.0f;
    
    // Apply meta upgrades to player
    ApplyMetaUpgrades();
}

void Game::ApplyMetaUpgrades() {
    // Max Health
    float healthBonus = g_MetaProgression.GetUpgradeValue(META_MAX_HEALTH);
    player.maxHealth += healthBonus;
    player.health = player.maxHealth;
    
    // Damage (will be applied when dealing damage)
    // Move Speed (will be applied in player movement)
    // XP Gain (will be applied when gaining XP)
    // Pickup Range (will be applied in orb/coin collection)
    // Starting Gold
    player.coins += (int)g_MetaProgression.GetUpgradeValue(META_START_GOLD);
    
    // Crit Chance (will be applied in damage calculation)
    // Bullet/Magic Damage (will be applied when dealing damage)
}

void Game::ToggleFullscreenMode() {
    if (isFullscreen) {
        // Switch to windowed mode
        ToggleFullscreen();
        SetWindowSize(windowedWidth, windowedHeight);
        WINDOW_WIDTH = windowedWidth;
        WINDOW_HEIGHT = windowedHeight;
        isFullscreen = false;
        
        // Update camera offset for new resolution
        worldCamera.offset = {WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT / 2.0f};
        
        TraceLog(LOG_INFO, "Switched to windowed mode: %dx%d", WINDOW_WIDTH, WINDOW_HEIGHT);
    } else {
        // Save current windowed size
        windowedWidth = WINDOW_WIDTH;
        windowedHeight = WINDOW_HEIGHT;
        
        // Switch to fullscreen
        int monitor = GetCurrentMonitor();
        SetWindowSize(GetMonitorWidth(monitor), GetMonitorHeight(monitor));
        ToggleFullscreen();
        
        WINDOW_WIDTH = GetMonitorWidth(monitor);
        WINDOW_HEIGHT = GetMonitorHeight(monitor);
        isFullscreen = true;
        
        // Update camera offset for new resolution
        worldCamera.offset = {WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT / 2.0f};
        
        TraceLog(LOG_INFO, "Switched to fullscreen mode: %dx%d", WINDOW_WIDTH, WINDOW_HEIGHT);
    }
}

void Game::AddScreenShake(float intensity) {
    screenShake += intensity * 0.3f; // Reduce shake to 30% of original
    if (screenShake > 8.0f) screenShake = 8.0f;  // Lower cap
}

void Game::SpawnExplosion(Vector2 pos, Color color, int count) {
    for (int i = 0; i < count; i++) {
        Particle p;
        p.Init(pos, color);
        particles.push_back(p);
    }
}

void Game::SaveHighScores() {
    FILE* file = fopen("highscores.dat", "wb");
    if (file) {
        fwrite(&bestSurvivalTime, sizeof(int), 1, file);
        fwrite(&bestKillCount, sizeof(int), 1, file);
        fwrite(&bestLevel, sizeof(int), 1, file);
        fwrite(&totalRuns, sizeof(int), 1, file);
        fclose(file);
        TraceLog(LOG_INFO, "High scores saved");
    }
}

void Game::LoadHighScores() {
    FILE* file = fopen("highscores.dat", "rb");
    if (file) {
        fread(&bestSurvivalTime, sizeof(int), 1, file);
        fread(&bestKillCount, sizeof(int), 1, file);
        fread(&bestLevel, sizeof(int), 1, file);
        fread(&totalRuns, sizeof(int), 1, file);
        fclose(file);
        TraceLog(LOG_INFO, "High scores loaded: %ds survival, %d kills, level %d, %d runs", 
                 bestSurvivalTime, bestKillCount, bestLevel, totalRuns);
    } else {
        // No save file, initialize to zero
        bestSurvivalTime = 0;
        bestKillCount = 0;
        bestLevel = 0;
        totalRuns = 0;
        TraceLog(LOG_INFO, "No high scores file found, starting fresh");
    }
}

void Game::LoadAudio() {
    audioLoaded = false;
    
    // Initialize audio device
    InitAudioDevice();
    
    if (!IsAudioDeviceReady()) {
        TraceLog(LOG_WARNING, "Audio device not ready, continuing without sound");
        return;
    }
    
    // Load music
    if (FileExists("sounds/01-Adventure1.mp3")) {
        menuMusic = LoadMusicStream("sounds/01-Adventure1.mp3");
        gameplayMusic = LoadMusicStream("sounds/01-Adventure1.mp3");
        SetMusicVolume(menuMusic, 0.5f);
        SetMusicVolume(gameplayMusic, 0.4f);
        TraceLog(LOG_INFO, "Loaded menu/gameplay music");
    } else {
        TraceLog(LOG_WARNING, "Menu music not found");
    }
    
    if (FileExists("sounds/02-BossBattle.mp3")) {
        bossMusic = LoadMusicStream("sounds/02-BossBattle.mp3");
        SetMusicVolume(bossMusic, 0.6f);
        TraceLog(LOG_INFO, "Loaded boss battle music");
    } else {
        TraceLog(LOG_WARNING, "Boss music not found");
    }
    
    // Load sound effects
    if (FileExists("sounds/8-bit-gun-shoot-5.wav")) {
        gunShootSound = LoadSound("sounds/8-bit-gun-shoot-5.wav");
        SetSoundVolume(gunShootSound, 0.3f);
        TraceLog(LOG_INFO, "Loaded gun shoot sound");
    } else {
        TraceLog(LOG_WARNING, "Gun shoot sound not found");
    }
    
    if (FileExists("sounds/lazer_shootgun.mp3")) {
        laserShootSound = LoadSound("sounds/lazer_shootgun.mp3");
        SetSoundVolume(laserShootSound, 0.4f);
        TraceLog(LOG_INFO, "Loaded laser shoot sound");
    } else {
        TraceLog(LOG_WARNING, "Laser shoot sound not found");
    }
    
    audioLoaded = true;
    TraceLog(LOG_INFO, "Audio system initialized successfully");
}

void Game::UnloadAudio() {
    if (!audioLoaded) return;
    
    StopMusicStream(menuMusic);
    StopMusicStream(gameplayMusic);
    StopMusicStream(bossMusic);
    
    UnloadMusicStream(menuMusic);
    UnloadMusicStream(gameplayMusic);
    UnloadMusicStream(bossMusic);
    
    UnloadSound(gunShootSound);
    UnloadSound(laserShootSound);
    
    CloseAudioDevice();
    
    TraceLog(LOG_INFO, "Audio system unloaded");
}
