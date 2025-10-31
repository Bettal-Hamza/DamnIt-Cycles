#include "../include/MetaProgression.h"
#include <cstdio>

// Global instance
MetaProgression g_MetaProgression;

// Define all upgrade information
static const MetaUpgrade UPGRADE_INFO[META_UPGRADE_COUNT] = {
    {"Max Health", "+10 Max HP", 50, 10, 10.0f},           // META_MAX_HEALTH
    {"Damage", "+5% Damage", 100, 10, 5.0f},               // META_DAMAGE
    {"Move Speed", "+5% Speed", 75, 6, 5.0f},              // META_MOVE_SPEED
    {"XP Gain", "+10% XP", 150, 5, 10.0f},                 // META_XP_GAIN
    {"Pickup Range", "+20% Range", 50, 8, 20.0f},          // META_PICKUP_RANGE
    {"Starting Gold", "+50 Gold", 100, 5, 50.0f},          // META_START_GOLD
    {"Crit Chance", "+2% Crit", 200, 10, 2.0f},            // META_CRIT_CHANCE
    {"Bullet Damage", "+10% Bullets", 150, 10, 10.0f},     // META_BULLET_DAMAGE
    {"Magic Damage", "+10% Magic", 150, 10, 10.0f},        // META_MAGIC_DAMAGE
    {"Luck", "+5% Drops", 100, 8, 5.0f},                   // META_LUCK
    {"Armor", "+2% Defense", 150, 10, 2.0f},               // META_ARMOR
    {"Regeneration", "+0.5 HP/sec", 200, 10, 0.5f}         // META_REGEN
};

MetaProgression::MetaProgression() {
    Init();
}

void MetaProgression::Init() {
    souls = 0;
    hasPlayedOnce = false;
    totalKills = 0;
    totalRuns = 0;
    bestLevel = 0;
    
    for (int i = 0; i < META_UPGRADE_COUNT; i++) {
        upgradeLevels[i] = 0;
    }
}

bool MetaProgression::CanAfford(MetaUpgradeType type) const {
    const MetaUpgrade& info = UPGRADE_INFO[type];
    int cost = info.GetCost(upgradeLevels[type]);
    return souls >= cost;
}

bool MetaProgression::CanUpgrade(MetaUpgradeType type) const {
    const MetaUpgrade& info = UPGRADE_INFO[type];
    return upgradeLevels[type] < info.maxLevel && CanAfford(type);
}

bool MetaProgression::PurchaseUpgrade(MetaUpgradeType type) {
    if (!CanUpgrade(type)) return false;
    
    const MetaUpgrade& info = UPGRADE_INFO[type];
    int cost = info.GetCost(upgradeLevels[type]);
    
    souls -= cost;
    upgradeLevels[type]++;
    Save();
    
    return true;
}

int MetaProgression::GetUpgradeLevel(MetaUpgradeType type) const {
    return upgradeLevels[type];
}

float MetaProgression::GetUpgradeValue(MetaUpgradeType type) const {
    const MetaUpgrade& info = UPGRADE_INFO[type];
    return info.valuePerLevel * upgradeLevels[type];
}

void MetaProgression::AddSouls(int amount) {
    souls += amount;
    Save();
}

void MetaProgression::OnRunComplete(int level, int kills) {
    hasPlayedOnce = true;
    totalRuns++;
    totalKills += kills;
    if (level > bestLevel) {
        bestLevel = level;
    }
    Save();
}

const MetaUpgrade& MetaProgression::GetUpgradeInfo(MetaUpgradeType type) {
    return UPGRADE_INFO[type];
}

void MetaProgression::Save() const {
    FILE* file = fopen("save.dat", "w");
    if (!file) return;
    
    fprintf(file, "%d\n", souls);
    fprintf(file, "%d\n", hasPlayedOnce ? 1 : 0);
    fprintf(file, "%d\n", totalKills);
    fprintf(file, "%d\n", totalRuns);
    fprintf(file, "%d\n", bestLevel);
    
    for (int i = 0; i < META_UPGRADE_COUNT; i++) {
        fprintf(file, "%d\n", upgradeLevels[i]);
    }
    
    fclose(file);
}

void MetaProgression::Load() {
    FILE* file = fopen("save.dat", "r");
    if (!file) {
        Init();
        return;
    }
    
    int hasPlayed;
    fscanf(file, "%d\n", &souls);
    fscanf(file, "%d\n", &hasPlayed);
    hasPlayedOnce = (hasPlayed == 1);
    fscanf(file, "%d\n", &totalKills);
    fscanf(file, "%d\n", &totalRuns);
    fscanf(file, "%d\n", &bestLevel);
    
    for (int i = 0; i < META_UPGRADE_COUNT; i++) {
        fscanf(file, "%d\n", &upgradeLevels[i]);
    }
    
    fclose(file);
}
