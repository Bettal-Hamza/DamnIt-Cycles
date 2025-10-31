#ifndef WEAPON_H
#define WEAPON_H

#include "raylib.h"
#include "Constants.h"
#include <cmath>

struct Weapon {
    WeaponType type;
    const char* name;
    float baseFireRate;
    int baseDamage;
    int bulletCount; // For shotgun spread
    float spread; // Bullet spread angle
    Color color;
    int damageUpgrade;
    int fireRateUpgrade;
    float shootTimer;
    
    void Init(WeaponType t);
    float GetFireRate();
    int GetDamage();
};

#endif // WEAPON_H
