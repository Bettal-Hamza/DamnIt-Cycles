#include "../include/UpgradeCard.h"
#include <cmath>

void UpgradeCard::Apply(Player* player) {
    switch(type) {
        case UPGRADE_GUN_DAMAGE:
            if (player->hasGun && player->gunWeapon.damageUpgrade < MAX_UPGRADE_LEVEL)
                player->gunWeapon.damageUpgrade++;
            break;
        case UPGRADE_GUN_FIRERATE:
            if (player->hasGun && player->gunWeapon.fireRateUpgrade < MAX_UPGRADE_LEVEL)
                player->gunWeapon.fireRateUpgrade++;
            break;
        case UPGRADE_MAGIC_DAMAGE:
            player->UpgradeMagic();
            break;
        case UPGRADE_MAGIC_UNLOCK:
            player->UnlockMagic();
            break;
        case UPGRADE_THUNDER_UNLOCK:
            player->hasThunder = true;
            player->thunderLevel = 1;
            break;
        case UPGRADE_THUNDER_DAMAGE:
            if (player->thunderLevel < MAX_UPGRADE_LEVEL)
                player->thunderLevel++;
            break;
        case UPGRADE_TORNADO_UNLOCK:
            player->hasTornado = true;
            player->tornadoLevel = 1;
            break;
        case UPGRADE_TORNADO_DAMAGE:
            if (player->tornadoLevel < MAX_UPGRADE_LEVEL)
                player->tornadoLevel++;
            break;
        case UPGRADE_MAX_HEALTH:
            player->maxHealth += 20;
            player->health += 20;
            break;
        case UPGRADE_HEAL:
            player->health = fminf(player->health + 50, player->maxHealth);
            break;
        case UPGRADE_MOVE_SPEED:
            if (player->speedUpgrade < MAX_UPGRADE_LEVEL)
                player->speedUpgrade++;
            break;
        case UPGRADE_NEW_GUN_SHOTGUN:
            player->SetGunWeapon(WEAPON_SHOTGUN);
            break;
        case UPGRADE_NEW_GUN_RIFLE:
            player->SetGunWeapon(WEAPON_RIFLE);
            break;
        case UPGRADE_NEW_GUN_SMG:
            player->SetGunWeapon(WEAPON_SMG);
            break;
        case UPGRADE_CRIT_CHANCE:
            if (player->critChanceBonus < 30)  // Max +30%
                player->critChanceBonus += 5;
            break;
        case UPGRADE_PICKUP_RANGE:
            if (player->pickupRangeBonus < 150)  // Max +150%
                player->pickupRangeBonus += 30;
            break;
        case UPGRADE_PROJ_COUNT:
            if (player->extraProjectiles < 3)  // Max +3 projectiles
                player->extraProjectiles++;
            break;
        case UPGRADE_PIERCING_SHOTS:
            player->hasPiercingShots = true;
            break;
        case UPGRADE_BOUNCING_SHOTS:
            player->hasBouncingShots = true;
            player->bouncingCount = 3;  // Bounce 3 times
            break;
        case UPGRADE_EXPLOSIVE_SHOTS:
            player->hasExplosiveShots = true;
            break;
        case UPGRADE_HOMING_SHOTS:
            player->hasHomingShots = true;
            break;
        case UPGRADE_CHAIN_LIGHTNING:
            player->hasChainLightning = true;
            player->chainCount = 3;  // Chain to 3 enemies
            break;
        case UPGRADE_SPLITTING_SHOTS:
            player->hasSplittingShots = true;
            break;
        case UPGRADE_ORBIT_FIRE:
            player->hasOrbitFire = true;
            break;
        case UPGRADE_RAPID_FIRE:
            player->hasRapidFire = true;
            break;
        case UPGRADE_LIFESTEAL:
            player->lifestealPercent = fminf(player->lifestealPercent + 10.0f, 50.0f);  // +10%, max 50%
            break;
        case UPGRADE_ARMOR:
            player->armorPercent = fminf(player->armorPercent + 20.0f, 80.0f);  // +20%, max 80%
            break;
        case UPGRADE_DODGE_CHANCE:
            player->dodgeChance = fminf(player->dodgeChance + 10.0f, 40.0f);  // +10%, max 40%
            break;
        case UPGRADE_DASH_COOLDOWN:
            player->dashCooldownReduction = fminf(player->dashCooldownReduction + 25.0f, 75.0f);  // -25%, max -75%
            break;
        case UPGRADE_PROJECTILE_SIZE:
            player->projectileSizeMultiplier += 0.3f;  // +30% size
            break;
        case UPGRADE_AOE_RADIUS:
            player->aoeRadiusMultiplier += 0.3f;  // +30% radius
            break;
        case UPGRADE_VAMPIRISM:
            player->vampirism += 1;  // +1 HP per kill
            break;
        case UPGRADE_THORNS:
            player->thornsPercent = fminf(player->thornsPercent + 20.0f, 100.0f);  // +20%, max 100%
            break;
        case UPGRADE_SHIELD_REGEN:
            player->shieldRegenRate += 1.0f;  // +1 HP/s
            break;
        case UPGRADE_CRITICAL_DAMAGE:
            player->critDamageMultiplier += 0.5f;  // +50% crit damage (2.0 -> 2.5 -> 3.0)
            break;
        case UPGRADE_LUCKY_COINS:
            player->coinDropMultiplier += 0.5f;  // +50% coins
            break;
        case UPGRADE_DOUBLE_XP:
            player->xpGainMultiplier += 0.25f;  // +25% XP
            break;
        case UPGRADE_INVULNERABLE_TIME:
            player->invulnerableTimeBonus += 0.5f;  // +0.5s invulnerability
            break;
            
        //
        #if 0
        case UPGRADE_CAST_ZEUS_BOLT:
            player->castAbility = CAST_ZEUS_BOLT;
            player->castCooldown = 5.0f;
            player->primaryGod = GOD_ZEUS;
            break;
        case UPGRADE_CAST_BLADE_RIFT:
            player->castAbility = CAST_BLADE_RIFT;
            player->castCooldown = 6.0f;
            player->primaryGod = GOD_ARES;
            break;
        case UPGRADE_CAST_SEEKING_ARROW:
            player->castAbility = CAST_SEEKING_ARROW;
            player->castCooldown = 5.0f;
            player->primaryGod = GOD_ARTEMIS;
            break;
        case UPGRADE_CAST_FROST_BLAST:
            player->castAbility = CAST_FROST_BLAST;
            player->castCooldown = 6.0f;
            player->primaryGod = GOD_DEMETER;
            break;
            
        //
        case UPGRADE_CALL_HEAVENS_WRATH:
            player->callAbility = CALL_HEAVENS_WRATH;
            player->callCooldown = 12.0f;
            if (player->primaryGod == GOD_NONE) player->primaryGod = GOD_ZEUS;
            else player->secondaryGod = GOD_ZEUS;
            break;
        case UPGRADE_CALL_DOOM_STRIKE:
            player->callAbility = CALL_DOOM_STRIKE;
            player->callCooldown = 15.0f;
            if (player->primaryGod == GOD_NONE) player->primaryGod = GOD_ARES;
            else player->secondaryGod = GOD_ARES;
            break;
        case UPGRADE_CALL_ARTEMIS_VOLLEY:
            player->callAbility = CALL_ARTEMIS_VOLLEY;
            player->callCooldown = 10.0f;
            if (player->primaryGod == GOD_NONE) player->primaryGod = GOD_ARTEMIS;
            else player->secondaryGod = GOD_ARTEMIS;
            break;
        case UPGRADE_CALL_GLACIAL_FIELD:
            player->callAbility = CALL_GLACIAL_FIELD;
            player->callCooldown = 18.0f;
            if (player->primaryGod == GOD_NONE) player->primaryGod = GOD_DEMETER;
            else player->secondaryGod = GOD_DEMETER;
            break;
        #endif  // End god abilities
        default:
            break;
    }
}
