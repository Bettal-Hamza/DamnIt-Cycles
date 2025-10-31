#include "../include/Tornado.h"
#include "../include/TextureManager.h"

void Tornado::Draw() {
    if (timer <= 0) return;
    
    float alpha = fminf(timer, 1.0f);  // Fade in and out
    
    // Try to use sprite sheet if available
    Texture2D* tornadoSheet = TextureManager::GetTornadoSheet();
    
    if (tornadoSheet && tornadoSheet->id > 0) {
        //
        
        // Calculate frame dimensions
        int frameWidth = tornadoSheet->width / COLUMNS;
        int frameHeight = tornadoSheet->height / ROWS;
        
        // Frame order: UL(0) -> UR(1) -> DL(2) -> DR(3)
        // Column = currentFrame % 2
        // Row = currentFrame / 2
        int col = currentFrame % COLUMNS;  // 0 or 1
        int row = currentFrame / ROWS;     // 0 or 1
        
        // Source rectangle (which frame to draw from sprite sheet)
        Rectangle source = {
            (float)(col * frameWidth),
            (float)(row * frameHeight),
            (float)frameWidth,
            (float)frameHeight
        };
        
        // Destination rectangle (where to draw on screen)
        // Make it 2x size for better visibility
        float renderSize = size * 3.0f;
        Rectangle dest = {
            position.x,
            position.y,
            renderSize,
            renderSize
        };
        
        // Origin is center of sprite
        Vector2 origin = {renderSize / 2.0f, renderSize / 2.0f};
        
        // Draw with glow effect layers (NO ROTATION)
        // Layer 1: Outer glow (cyan)
        DrawTexturePro(*tornadoSheet, source, dest, origin, 0.0f, Fade(SKYBLUE, alpha * 0.5f));
        
        // Layer 2: Main sprite
        DrawTexturePro(*tornadoSheet, source, dest, origin, 0.0f, Fade(WHITE, alpha));
        
        // Optional: Direction indicator (small arrow)
        Vector2 arrowEnd = Vector2Add(position, Vector2Scale(direction, size * 0.5f));
        DrawLineEx(position, arrowEnd, 2.0f, Fade(BLUE, alpha * 0.3f));
        
    } else {
        //
        
        // Draw spinning tornado particles
        for (int i = 0; i < 12; i++) {
            float angle = (rotation + i * 30.0f) * DEG2RAD;
            float radius = size * (0.3f + 0.7f * ((float)i / 12.0f));
            Vector2 particlePos = {
                position.x + cosf(angle) * radius,
                position.y + sinf(angle) * radius
            };
            
            float particleSize = 6.0f - (i * 0.3f);
            DrawCircleV(particlePos, particleSize, Fade(SKYBLUE, alpha * 0.7f));
            DrawCircleV(particlePos, particleSize * 0.5f, Fade(WHITE, alpha * 0.5f));
        }
        
        // Center core
        DrawCircleV(position, size * 0.3f, Fade(DARKBLUE, alpha * 0.4f));
        
        // Direction indicator
        Vector2 arrowEnd = Vector2Add(position, Vector2Scale(direction, size));
        DrawLineEx(position, arrowEnd, 2.0f, Fade(BLUE, alpha * 0.5f));
    }
}
