#pragma once
#include "raylib.h"

class TextureManager {
private:
    static Texture2D coinTexture;
    static Texture2D soulTexture;
    static Texture2D playerTexture;
    static Texture2D enemyTexture;
    static Texture2D tornadoSheet;
    static Texture2D thunderSheet;
    static Texture2D expGemTexture;
    
    static bool texturesLoaded;

public:
    static void LoadAll();
    static void UnloadAll();
    
    // Getters
    static Texture2D* GetCoin() { return &coinTexture; }
    static Texture2D* GetSoul() { return &soulTexture; }
    static Texture2D* GetPlayer() { return &playerTexture; }
    static Texture2D* GetEnemy() { return &enemyTexture; }
    static Texture2D* GetTornadoSheet() { return &tornadoSheet; }
    static Texture2D* GetThunderSheet() { return &thunderSheet; }
    static Texture2D* GetExpGem() { return &expGemTexture; }
    
    static bool IsLoaded() { return texturesLoaded; }
};
