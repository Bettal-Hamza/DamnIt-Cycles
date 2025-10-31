#ifndef METAPROGRESSION_H
#define METAPROGRESSION_H

#include <string>
#include <cmath>

// Permanent upgrade types
enum MetaUpgradeType {
    META_MAX_HEALTH = 0,
    META_DAMAGE,
    META_MOVE_SPEED,
    META_XP_GAIN,
    META_PICKUP_RANGE,
    META_START_GOLD,
    META_CRIT_CHANCE,
    META_BULLET_DAMAGE,
    META_MAGIC_DAMAGE,
    META_LUCK,           // Drop chance bonus
    META_ARMOR,          // Damage reduction
    META_REGEN,          // Health regeneration per second
    META_UPGRADE_COUNT
};

struct MetaUpgrade {
    const char* name;
    const char* description;
    int baseCost;
    int maxLevel;
    float valuePerLevel;
    
    int GetCost(int currentLevel) const {
        // Cost increases: base * (1.5 ^ currentLevel)
        return (int)(baseCost * pow(1.5f, currentLevel));
    }
};

class MetaProgression {
public:
    int souls;
    int upgradeLevels[META_UPGRADE_COUNT];
    bool hasPlayedOnce;  // Unlocks upgrade shop after first death
    
    // Stats tracking
    int totalKills;
    int totalRuns;
    int bestLevel;
    
    MetaProgression();
    
    void Init();
    bool CanAfford(MetaUpgradeType type) const;
    bool CanUpgrade(MetaUpgradeType type) const;
    bool PurchaseUpgrade(MetaUpgradeType type);
    int GetUpgradeLevel(MetaUpgradeType type) const;
    float GetUpgradeValue(MetaUpgradeType type) const;
    
    void AddSouls(int amount);
    void OnRunComplete(int level, int kills);
    
    // Save/Load
    void Save() const;
    void Load();
    
    // Get upgrade info
    static const MetaUpgrade& GetUpgradeInfo(MetaUpgradeType type);
};

// Global meta progression instance
extern MetaProgression g_MetaProgression;

#endif // METAPROGRESSION_H
