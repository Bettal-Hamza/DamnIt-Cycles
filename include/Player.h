#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"
#include "raymath.h"
#include "Constants.h"
#include "Weapon.h"

struct Player {
    Vector2 position;
    float angle;
    bool alive;
    float health;
    float maxHealth;
    float invulnerableTimer;
    int speedUpgrade;
    int critChanceBonus;      // Bonus crit chance from upgrades
    int pickupRangeBonus;     // Bonus pickup range %
    int extraProjectiles;     // Extra projectiles per shot
    
    // Dash system
    bool isDashing;           // Currently dashing
    float dashTimer;          // Dash duration timer
    float dashCooldown;       // Cooldown between dashes
    float dashCooldownTimer;  // Current cooldown timer
    Vector2 dashDirection;    // Direction of dash
    float dashSpeed;          // Speed multiplier during dash
    float dashDuration;       // How long dash lasts
    float dashDistance;       // Total distance to dash
    Weapon gunWeapon;         // Gun slot (pistol, shotgun, etc.)
    bool hasGun;
    bool hasMagic;            // Magic slot (orbits, etc.)
    int magicLevel;           // Level of magic weapon (for damage scaling)
    float orbitAngle1;        // Angle for first orbit
    float orbitAngle2;        // Angle for second orbit
    
    // Thunder magic
    bool hasThunder;
    int thunderLevel;
    float thunderCooldown;
    float thunderTimer;
    
    // Tornado magic
    bool hasTornado;
    int tornadoLevel;
    float tornadoCooldown;
    float tornadoTimer;
    
    // EXP System
    int currentExp;
    int expToNextLevel;
    int playerLevel;
    
    // Coins
    int coins;
    
    // Special weapon abilities
    bool hasPiercingShots;
    bool hasBouncingShots;
    bool hasExplosiveShots;
    bool hasHomingShots;
    bool hasChainLightning;
    bool hasSplittingShots;
    bool hasOrbitFire;
    bool hasRapidFire;
    
    int bouncingCount;
    int chainCount;
    
    // Stat bonuses
    float lifestealPercent;
    float armorPercent;
    float dodgeChance;
    float dashCooldownReduction;
    float projectileSizeMultiplier;
    float aoeRadiusMultiplier;
    int vampirism;
    float thornsPercent;
    float shieldRegenRate;
    float critDamageMultiplier;
    float coinDropMultiplier;
    float xpGainMultiplier;
    float invulnerableTimeBonus;
    
    // Active abilities (J/K keys)
    bool hasRapidBurst;
    float rapidBurstCooldown;
    float rapidBurstTimer;
    float rapidBurstActive;
    
    bool hasDamageSurge;
    float damageSurgeCooldown;
    float damageSurgeTimer;
    float damageSurgeActive;
    
    // Sprite animation
    int currentFrame;
    float frameTimer;
    static constexpr int FRAME_COUNT = 5;
    static constexpr int COLUMNS = 2;
    static constexpr int ROWS = 3;
    static constexpr float FRAME_SPEED = 0.15f;
    
    void Init();
    void SetGunWeapon(WeaponType type);
    void UnlockMagic();
    void UpgradeMagic();
    void TakeDamage(float damage);
    void Dash(Vector2 direction);
    bool CanDash();
    void AddExp(int exp);
    bool CanLevelUp();
    void LevelUp();
    int GetExpForLevel(int level);
    float GetSpeed();
    void GetOrbitPositions(Vector2& circle1Pos, Vector2& circle2Pos);
    void Update(float dt);
    void Draw();
    void DrawDashCooldown();
    
    // Active ability methods
    void UseRapidBurst();
    void UseDamageSurge();
    bool CanUseRapidBurst();
    bool CanUseDamageSurge();
    void DrawBuffCooldowns();
};

#endif // PLAYER_H
