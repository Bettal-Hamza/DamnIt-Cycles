#ifndef UPGRADECARD_H
#define UPGRADECARD_H

#include "raylib.h"
#include "Constants.h"
#include "Player.h"

struct UpgradeCard {
    UpgradeType type;
    const char* title;
    const char* description;
    Color color;
    
    void Apply(Player* player);
};

#endif // UPGRADECARD_H
