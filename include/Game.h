#ifndef GAME_H
#define GAME_H

#include "raylib.h"
#include "Player.h"
#include "Bullet.h"
#include "Enemy.h"
#include "UpgradeCard.h"
#include "Thunder.h"
#include "Tornado.h"
#include "Boss.h"
#include "GodAbilities.h"
#include <vector>

struct DamageNumber {
    Vector2 position;
    Vector2 startPosition;
    float value;
    float timer;
    float maxTimer;
    Color color;
    bool isHeal;
    bool isCrit;
    float scale;  // Size multiplier
    float horizontalOffset;  // Arc movement
    
    void Init(Vector2 pos, float dmg, Color col, bool heal = false, bool crit = false) {
        position = pos;
        startPosition = pos;
        value = dmg;
        maxTimer = 1.2f;  // Display for 1.2 seconds
        timer = maxTimer;
        color = col;
        isHeal = heal;
        isCrit = crit;
        
        // Crits are BIGGER and more prominent (Diablo III style)
        if (crit) {
            scale = 1.8f;  // 80% larger
            maxTimer = 1.5f;  // Last longer
            timer = maxTimer;
        } else {
            scale = 1.0f;
        }
        
        // Random horizontal offset for variety
        horizontalOffset = GetRandomValue(-20, 20);
    }
    
    void Update(float dt) {
        timer -= dt;
        
        // Float upward with arc motion (more natural)
        float progress = 1.0f - (timer / maxTimer);  // 0 to 1
        position.y = startPosition.y - (80.0f * progress);  // Move up 80px total
        
        // Slight arc motion
        position.x = startPosition.x + horizontalOffset * sinf(progress * PI);
    }
    
    void Draw() {
        if (timer > 0.0f) {
            float alpha = timer / maxTimer;  // Fade out
            
            // Format text with + for healing
            const char* text;
            if (isHeal) {
                text = TextFormat("+%.0f", value);
            } else {
                text = TextFormat("%.0f", value);
            }
            
            // Calculate size based on scale
            int baseFontSize = 22;
            int fontSize = (int)(baseFontSize * scale);
            
            // Add "pop" effect for crits (scale bounce at start)
            if (isCrit && timer > maxTimer * 0.8f) {
                float popProgress = (maxTimer - timer) / (maxTimer * 0.2f);  // 0 to 1 in first 20%
                float popScale = 1.0f + (0.3f * sinf(popProgress * PI));  // Bounce effect
                fontSize = (int)(fontSize * popScale);
            }
            
            int textWidth = MeasureText(text, fontSize);
            int drawX = (int)(position.x - textWidth / 2.0f);
            int drawY = (int)position.y;
            
            // Draw outline for better visibility (black shadow)
            for (int offsetX = -1; offsetX <= 1; offsetX++) {
                for (int offsetY = -1; offsetY <= 1; offsetY++) {
                    if (offsetX != 0 || offsetY != 0) {
                        DrawText(text, drawX + offsetX, drawY + offsetY, fontSize, Fade(BLACK, alpha * 0.8f));
                    }
                }
            }
            
            // Draw main text
            DrawText(text, drawX, drawY, fontSize, Fade(color, alpha));
        }
    }
    
    bool IsExpired() const {
        return timer <= 0.0f;
    }
};

struct ExpOrb {
    Vector2 position;
    Vector2 velocity;
    int expValue;
    float timer;
    float attractTimer;  // Time before attracted to player
    bool collected;
    
    void Init(Vector2 pos, int exp) {
        position = pos;
        expValue = exp;
        timer = 999999.0f;  // Never disappear (permanent)
        attractTimer = 0.3f;  // Wait 0.3s before attracting
        collected = false;
        // Small random spread
        float angle = GetRandomValue(0, 360) * DEG2RAD;
        velocity = {cosf(angle) * 50.0f, sinf(angle) * 50.0f};
    }
    
    void Update(float dt, Vector2 playerPos) {
        if (collected) return;
        
        timer -= dt;
        attractTimer -= dt;
        
        // Apply friction
        velocity.x *= 0.95f;
        velocity.y *= 0.95f;
        
        // Attract to player after delay
        if (attractTimer <= 0.0f) {
            Vector2 dir = Vector2Subtract(playerPos, position);
            float dist = Vector2Length(dir);
            
            if (dist > 0) {
                dir = Vector2Normalize(dir);
                
                // Speed increases exponentially as distance decreases
                // Close distance = high speed, far distance = low speed
                float maxAttractDist = 300.0f;  // Max distance for attraction
                float distanceFactor = 1.0f - (dist / maxAttractDist);  // 0 to 1, higher when closer
                distanceFactor = fmaxf(0.0f, distanceFactor);  // Clamp to 0 minimum
                
                // Base speed increases dramatically when closer
                float baseSpeed = 200.0f;
                float boostSpeed = 600.0f * (distanceFactor * distanceFactor);  // Quadratic increase
                float attractSpeed = baseSpeed + boostSpeed;
                
                velocity = Vector2Add(velocity, Vector2Scale(dir, attractSpeed * dt));
            }
            
            // Collect if close enough
            if (dist < 30.0f) {
                collected = true;
            }
        }
        
        position = Vector2Add(position, Vector2Scale(velocity, dt));
    }
    
    void Draw() {
        if (collected) return;
        
        float pulse = 0.8f + 0.2f * sinf(timer * 8.0f);
        Color expColor = {100, 200, 255, 255};  // Cyan
        
        // Glow
        DrawCircleV(position, 12.0f * pulse, Fade(expColor, 0.3f));
        DrawCircleV(position, 8.0f, expColor);
        DrawCircleV(position, 6.0f, Fade(WHITE, 0.8f));
        DrawCircleV(position, 3.0f, expColor);
    }
    
    bool IsExpired() const {
        return timer <= 0.0f || collected;
    }
};

struct Coin {
    Vector2 position;
    Vector2 velocity;
    int value;
    float timer;
    float attractTimer;
    bool collected;
    float bounceOffset;
    float pulseTimer;
    
    void Init(Vector2 pos, int coinValue) {
        position = pos;
        value = coinValue;
        timer = 15.0f;  // Disappear after 15 seconds
        attractTimer = 0.2f;  // Wait 0.2s before attracting
        collected = false;
        pulseTimer = 0.0f;
        bounceOffset = 0.0f;
        
        // Small random spread
        float angle = GetRandomValue(0, 360) * DEG2RAD;
        velocity = {cosf(angle) * 60.0f, sinf(angle) * 60.0f};
    }
    
    void Update(float dt, Vector2 playerPos) {
        if (collected) return;
        
        timer -= dt;
        attractTimer -= dt;
        pulseTimer += dt;
        bounceOffset = sinf(pulseTimer * 3.0f) * 3.0f;  // Gentle bounce
        
        // Apply friction
        velocity.x *= 0.92f;
        velocity.y *= 0.92f;
        
        // Attract to player after delay
        if (attractTimer <= 0.0f) {
            Vector2 dir = Vector2Subtract(playerPos, position);
            float dist = Vector2Length(dir);
            
            if (dist > 0) {
                dir = Vector2Normalize(dir);
                
                // Magnetic attraction
                float maxAttractDist = 350.0f;
                float distanceFactor = 1.0f - (dist / maxAttractDist);
                distanceFactor = fmaxf(0.0f, distanceFactor);
                
                float baseSpeed = 180.0f;
                float boostSpeed = 700.0f * (distanceFactor * distanceFactor);
                float attractSpeed = baseSpeed + boostSpeed;
                
                velocity = Vector2Add(velocity, Vector2Scale(dir, attractSpeed * dt));
            }
            
            // Collect if close enough
            if (dist < 25.0f) {
                collected = true;
            }
        }
        
        position = Vector2Add(position, Vector2Scale(velocity, dt));
    }
    
    void Draw() {
        if (collected) return;
        
        float pulse = 0.9f + 0.1f * sinf(pulseTimer * 5.0f);
        Color goldColor = {255, 215, 0, 255};  // Gold
        
        Vector2 drawPos = {position.x, position.y + bounceOffset};
        
        // Outer glow
        DrawCircleV(drawPos, 12.0f * pulse, Fade(goldColor, 0.3f));
        
        // Coin body
        DrawCircleV(drawPos, 9.0f, goldColor);
        DrawCircleV(drawPos, 7.0f, Fade(YELLOW, 0.8f));
        
        // Inner highlight
        DrawCircleV({drawPos.x - 2, drawPos.y - 2}, 2.5f, Fade(WHITE, 0.7f));
        
        // Sparkle effect
        if (sinf(pulseTimer * 8.0f) > 0.7f) {
            DrawCircleV({drawPos.x + 8, drawPos.y - 6}, 2, WHITE);
        }
    }
    
    bool IsExpired() const {
        return timer <= 0.0f || collected;
    }
};

// Simple particle for explosions
struct Particle {
    Vector2 position;
    Vector2 velocity;
    Color color;
    float lifetime;
    float maxLifetime;
    float size;
    
    void Init(Vector2 pos, Color col) {
        position = pos;
        color = col;
        
        // Random velocity in all directions
        float angle = GetRandomValue(0, 360) * (PI / 180.0f);
        float speed = GetRandomValue(50, 200);
        velocity = {cosf(angle) * speed, sinf(angle) * speed};
        
        maxLifetime = GetRandomValue(30, 80) / 100.0f;  // 0.3-0.8 seconds
        lifetime = maxLifetime;
        size = GetRandomValue(3, 8);
    }
    
    void Update(float dt) {
        position = Vector2Add(position, Vector2Scale(velocity, dt));
        velocity = Vector2Scale(velocity, 0.95f);  // Friction
        lifetime -= dt;
    }
    
    void Draw() {
        float alpha = lifetime / maxLifetime;
        Color fadeColor = color;
        fadeColor.a = (unsigned char)(255 * alpha);
        DrawCircleV(position, size * alpha, fadeColor);
    }
    
    bool IsExpired() const {
        return lifetime <= 0.0f;
    }
};

// Fire trail damage area
struct FireTrail {
    Vector2 position;
    float lifetime;
    float maxLifetime;
    float radius;
    int damage;
    float damageTimer;
    float damageInterval;
    
    void Init(Vector2 pos, int dmg) {
        position = pos;
        damage = dmg;
        maxLifetime = 1.5f;
        lifetime = maxLifetime;
        radius = 20.0f;
        damageTimer = 0.0f;
        damageInterval = 0.2f;
    }
    
    void Update(float dt) {
        lifetime -= dt;
        damageTimer += dt;
    }
    
    void Draw() {
        float alpha = lifetime / maxLifetime;
        Color fireColor1 = {255, 100, 0, (unsigned char)(180 * alpha)};
        Color fireColor2 = {255, 200, 0, (unsigned char)(100 * alpha)};
        DrawCircleV(position, radius * alpha, fireColor1);
        DrawCircleV(position, radius * 0.6f * alpha, fireColor2);
    }
    
    bool IsExpired() const {
        return lifetime <= 0.0f;
    }
    
    bool CanDamage() const {
        return damageTimer >= damageInterval;
    }
    
    void ResetDamageTimer() {
        damageTimer = 0.0f;
    }
};

enum GameState {
    STATE_MAIN_MENU,
    STATE_UPGRADE_SHOP,
    STATE_PLAYING,
    STATE_PAUSED,
    STATE_GAME_OVER
};

struct Game {
    Player player;
    std::vector<Bullet> bullets;
    std::vector<Enemy> enemies;
    std::vector<EnemyProjectile> enemyProjectiles;  // Enemy shooter attacks
    std::vector<DamageNumber> damageNumbers;  // Damage number display
    std::vector<ExpOrb> expOrbs;
    std::vector<Lightning> lightnings;
    std::vector<Tornado> tornadoes;
    std::vector<Particle> particles;
    std::vector<FireTrail> fireTrails;
    
    // God ability projectiles
    std::vector<ZeusBolt> zeusBolts;
    std::vector<BladeRift> bladeRifts;
    std::vector<SeekingArrow> seekingArrows;
    std::vector<FrostBlast> frostBlasts;
    
    // Camera for huge open world
    Camera2D worldCamera;
    
    // BOSS SYSTEM
    Boss* currentBoss;  // Active boss fight (nullptr if no boss)
    std::vector<BossProjectile> bossProjectiles;  // Boss attacks
    bool bossSpawned[3];  // Track which bosses have spawned (5min, 10min, 15min)
    bool bossDefeated[3];  // Track which bosses were defeated
    
    float spawnTimer;
    float spawnInterval;
    
    // Smart spawning system
    int currentEnemyCount;        // Active enemies on screen
    int maxEnemies;               // Max enemies allowed (dynamic)
    int baseMaxEnemies;           // Base max (50)
    float spawnWaveTimer;         // Timer for spawn waves
    float spawnWaveCooldown;      // Cooldown between waves (1-3s)
    int enemiesPerWave;           // Enemies to spawn per wave
    float difficultyMultiplier;   // Increases over time
    
    float gameTime;  // Total game time (for continuous spawning)
    float runDuration;  // Time limit for run (15 minutes)
    const float RUN_TIME_LIMIT = 900.0f;  // 15 minutes in seconds
    bool victory;  // True if player survived the time limit
    int score;
    int enemiesKilled;
    int soulsThisRun;  // Souls collected this run
    bool gameOver;
    bool showingUpgradeCards;
    UpgradeCard upgradeCards[3];
    int hoveredCard;
    
    // High score tracking
    int bestSurvivalTime;  // In seconds
    int bestKillCount;
    int bestLevel;
    int totalRuns;
    
    // DPS tracking
    float totalDamageDealt;
    float dpsWindow;  // Time window for DPS calculation (1 second)
    float currentDPS;
    
    // Game state
    GameState currentState;
    int hoveredUpgrade;  // For upgrade shop
    
    // Screen shake
    float screenShake;
    float shakeDecay;
    
    // Display settings
    bool isFullscreen;
    int windowedWidth;
    int windowedHeight;
    
    // Audio
    Music menuMusic;
    Music gameplayMusic;
    Music bossMusic;
    Sound gunShootSound;
    Sound laserShootSound;
    bool audioLoaded;
    
    void LoadAudio();
    void UnloadAudio();
    void ToggleFullscreenMode();
    void AddScreenShake(float intensity);
    void SpawnExplosion(Vector2 pos, Color color, int count);
    void GenerateUpgradeCards();
    void Init();
    void StartNewRun();  // Start a fresh game run
    void SaveHighScores();  // Save high scores to file
    void LoadHighScores();  // Load high scores from file
    void Update(float dt);
    void UpdateMainMenu(float dt);
    void UpdateUpgradeShop(float dt);
    void UpdatePlaying(float dt);
    void UpdatePaused(float dt);
    void UpdateGameOver(float dt);
    void Draw();
    void DrawMainMenu();
    void DrawUpgradeShop();
    void DrawPaused();
    void DrawGameOver();
    void ApplyMetaUpgrades();  // Apply permanent upgrades to player
};

#endif // GAME_H
