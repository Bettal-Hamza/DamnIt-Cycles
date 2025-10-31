#include "../include/TextureManager.h"
#include <iostream>

// Initialize static members
Texture2D TextureManager::coinTexture = {};
Texture2D TextureManager::soulTexture = {};
Texture2D TextureManager::playerTexture = {};
Texture2D TextureManager::enemyTexture = {};
Texture2D TextureManager::tornadoSheet = {};
Texture2D TextureManager::thunderSheet = {};
Texture2D TextureManager::expGemTexture = {};
bool TextureManager::texturesLoaded = false;

void TextureManager::LoadAll() {
    if (texturesLoaded) return;
    
    // Try to load textures, if file doesn't exist, texture.id will be 0
    // We'll check texture.id > 0 before using textures
    
    // Load coin texture
    if (FileExists("textures/coin.png")) {
        coinTexture = LoadTexture("textures/coin.png");
        std::cout << "Loaded coin texture" << std::endl;
    }
    
    // Load soul texture
    if (FileExists("textures/soul.png")) {
        soulTexture = LoadTexture("textures/soul.png");
        std::cout << "Loaded soul texture" << std::endl;
    }
    
    // Load player texture
    if (FileExists("textures/player.png")) {
        playerTexture = LoadTexture("textures/player.png");
        std::cout << "Loaded player texture" << std::endl;
    }
    
    // Load enemy texture
    if (FileExists("textures/enemy.png")) {
        enemyTexture = LoadTexture("textures/enemy.png");
        std::cout << "Loaded enemy texture" << std::endl;
    }
    
    // Load tornado sprite sheet (2x2 grid, 4 frames)
    if (FileExists("textures/tornado_sheet.png")) {
        tornadoSheet = LoadTexture("textures/tornado_sheet.png");
        std::cout << "Loaded tornado sprite sheet (" << tornadoSheet.width << "x" << tornadoSheet.height << ")" << std::endl;
    }
    
    // Load thunder sprite sheet (if you make one later)
    if (FileExists("textures/thunder_sheet.png")) {
        thunderSheet = LoadTexture("textures/thunder_sheet.png");
        std::cout << "Loaded thunder sprite sheet" << std::endl;
    }
    
    // Load exp gem texture
    if (FileExists("textures/exp_gem.png")) {
        expGemTexture = LoadTexture("textures/exp_gem.png");
        std::cout << "Loaded exp gem texture" << std::endl;
    }
    
    texturesLoaded = true;
}

void TextureManager::UnloadAll() {
    if (!texturesLoaded) return;
    
    if (coinTexture.id > 0) UnloadTexture(coinTexture);
    if (soulTexture.id > 0) UnloadTexture(soulTexture);
    if (playerTexture.id > 0) UnloadTexture(playerTexture);
    if (enemyTexture.id > 0) UnloadTexture(enemyTexture);
    if (tornadoSheet.id > 0) UnloadTexture(tornadoSheet);
    if (thunderSheet.id > 0) UnloadTexture(thunderSheet);
    if (expGemTexture.id > 0) UnloadTexture(expGemTexture);
    
    texturesLoaded = false;
}
