#include "raylib.h"
#include "include/Game.h"
#include "include/Constants.h"
#include "include/TextureManager.h"

int main() {
    // Start in windowed mode with default size (1920x1080)
    WINDOW_WIDTH = 1920;
    WINDOW_HEIGHT = 1080;
    
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Survival Shooter");
    
    SetTargetFPS(60);
    
    // Load all textures
    TextureManager::LoadAll();
    
    Game game;
    game.Init();
    
    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        
        game.Update(dt);
        
        BeginDrawing();
        ClearBackground(BLACK);
        
        game.Draw();
        
        // Show FPS (temporary)
        DrawText(TextFormat("FPS: %d", GetFPS()), WINDOW_WIDTH - 500, 10, 30, GREEN);
        
        EndDrawing();
    }
    
    // Unload textures before closing
    TextureManager::UnloadAll();
    
    CloseWindow();
    return 0;
}
