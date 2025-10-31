#include "../include/Weapon.h"

void Weapon::Init(WeaponType t) {
    type = t;
    damageUpgrade = 0;
    fireRateUpgrade = 0;
    shootTimer = 0.0f;
    
    // All weapons normalized to 1-100 damage scale
    switch(type) {
        case WEAPON_PISTOL:
            name = "Pistol";
            baseFireRate = 0.8f;
            baseDamage = 18;  // 18 damage per shot (2 shots to kill early 40 HP enemies)
            bulletCount = 1;
            spread = 0.0f;
            color = GRAY;
            break;
        case WEAPON_SHOTGUN:
            name = "Shotgun";
            baseFireRate = 2.0f;
            baseDamage = 12;  // 12 damage × 5 pellets = 60 total if all hit
            bulletCount = 5;
            spread = 0.4f;
            color = ORANGE;
            break;
        case WEAPON_RIFLE:
            name = "Rifle";
            baseFireRate = 0.6f;
            baseDamage = 30;  // 30 damage (high damage, slow fire rate)
            bulletCount = 1;
            spread = 0.0f;
            color = GREEN;
            break;
        case WEAPON_SMG:
            name = "SMG";
            baseFireRate = 0.3f;
            baseDamage = 12;  // 12 damage (medium damage, very fast fire rate)
            bulletCount = 1;
            spread = 0.15f;
            color = PURPLE;
            break;
        default:
            name = "Unknown";
            baseFireRate = 1.0f;
            baseDamage = 18;
            bulletCount = 1;
            spread = 0.0f;
            color = WHITE;
            break;
    }
}

float Weapon::GetFireRate() {
    return baseFireRate * fmaxf(0.3f, 1.0f - fireRateUpgrade * 0.12f);
}

int Weapon::GetDamage() {
    // Each upgrade adds +5 damage (5% of base 100 HP)
    return baseDamage + (damageUpgrade * 5);
}
