#ifndef CONSTANTS_H
#define CONSTANTS_H

#include "raylib.h"

#ifndef PI
#define PI 3.14159265358979323846f
#endif

// Window settings (will be set in main() based on fullscreen resolution)
extern int WINDOW_WIDTH;
extern int WINDOW_HEIGHT;

// World settings - HUGE open world
const int WORLD_WIDTH = 8000;   // 8000 pixels wide (5x typical screen)
const int WORLD_HEIGHT = 6000;  // 6000 pixels tall (5x typical screen)

// Game constants
const int BORDER_SIZE = 40;
const float PLAYER_SIZE = 12.0f;
const float PLAYER_SPEED = 300.0f;
const float BULLET_SIZE = 8.0f;
const float ENEMY_SIZE = 20.0f;
const float BULLET_SPEED = 500.0f;
const float BASE_ENEMY_SPEED = 100.0f;
const float SPAWN_WARNING_TIME = 1.5f;
const float MAX_HEALTH = 120.0f;  // Player starts with 120 HP (was 100 - gives more survivability)
const float WAVE_DURATION = 20.0f; // 20 seconds per wave (Brotato style)
const int MAX_UPGRADE_LEVEL = 5; // Max level for any upgrade

// Magic constants (normalized to 1-100 damage scale)
const float ORBIT_CIRCLE_SIZE = 15.0f;
const float ORBIT_DAMAGE = 15.0f;        // 15 damage per hit
const float THUNDER_BASE_DAMAGE = 25.0f;  // 25 damage base
const float TORNADO_BASE_DAMAGE = 12.0f;  // 12 damage per hit

enum WeaponType {
    WEAPON_PISTOL,
    WEAPON_SHOTGUN,
    WEAPON_RIFLE,
    WEAPON_SMG,
    WEAPON_COUNT
};

// God ability system
enum GodType {
    GOD_NONE,
    GOD_ZEUS,
    GOD_ARES,
    GOD_ARTEMIS,
    GOD_ATHENA,
    GOD_DEMETER,
    GOD_DIONYSUS,
    GOD_POSEIDON,
    GOD_APHRODITE,
    GOD_HEPHAESTUS,
    GOD_CHRONOS,
    GOD_COUNT
};

enum CastAbility {
    CAST_NONE,
    CAST_ZEUS_BOLT,
    CAST_BLADE_RIFT,
    CAST_SEEKING_ARROW,
    CAST_DIVINE_SHIELD,
    CAST_FROST_BLAST,
    CAST_TRIPPY_SHOT,
    CAST_TIDAL_WAVE,
    CAST_CRUSH_SHOT,
    CAST_BOMB,
    CAST_TIME_BOLT,
    CAST_COUNT
};

enum CallAbility {
    CALL_NONE,
    CALL_HEAVENS_WRATH,
    CALL_DOOM_STRIKE,
    CALL_ARTEMIS_VOLLEY,
    CALL_PHALANX_STRIKE,
    CALL_GLACIAL_FIELD,
    CALL_FESTIVE_FOG,
    CALL_POSEIDON_RAGE,
    CALL_APHRODITE_CHARM,
    CALL_AUTO_TURRET,
    CALL_CHRONO_SHIFT,
    CALL_COUNT
};

enum UpgradeType {
    UPGRADE_GUN_DAMAGE,
    UPGRADE_GUN_FIRERATE,
    UPGRADE_MAGIC_DAMAGE,
    UPGRADE_MAGIC_UNLOCK,
    UPGRADE_THUNDER_UNLOCK,
    UPGRADE_THUNDER_DAMAGE,
    UPGRADE_TORNADO_UNLOCK,
    UPGRADE_TORNADO_DAMAGE,
    UPGRADE_MAX_HEALTH,
    UPGRADE_HEAL,
    UPGRADE_MOVE_SPEED,
    UPGRADE_NEW_GUN_SHOTGUN,
    UPGRADE_NEW_GUN_RIFLE,
    UPGRADE_NEW_GUN_SMG,
    UPGRADE_CRIT_CHANCE,      // +5% crit chance
    UPGRADE_PICKUP_RANGE,     // +30% pickup range
    UPGRADE_PROJ_COUNT,
    
    // Special weapon abilities
    UPGRADE_PIERCING_SHOTS,
    UPGRADE_BOUNCING_SHOTS,
    UPGRADE_EXPLOSIVE_SHOTS,
    UPGRADE_HOMING_SHOTS,
    UPGRADE_CHAIN_LIGHTNING,
    UPGRADE_SPLITTING_SHOTS,
    UPGRADE_ORBIT_FIRE,
    UPGRADE_RAPID_FIRE,
    
    // Additional upgrades
    UPGRADE_LIFESTEAL,
    UPGRADE_ARMOR,
    UPGRADE_DODGE_CHANCE,
    UPGRADE_DASH_COOLDOWN,
    UPGRADE_PROJECTILE_SIZE,
    UPGRADE_AOE_RADIUS,
    UPGRADE_VAMPIRISM,
    UPGRADE_THORNS,
    UPGRADE_SHIELD_REGEN,
    UPGRADE_CRITICAL_DAMAGE,
    UPGRADE_LUCKY_COINS,
    UPGRADE_DOUBLE_XP,
    UPGRADE_INVULNERABLE_TIME,
    
    // Active skills (J/K keys)
    UPGRADE_RAPID_BURST,
    UPGRADE_DAMAGE_SURGE,
    
    UPGRADE_COUNT
};

#endif // CONSTANTS_H
