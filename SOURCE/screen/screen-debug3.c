// Debug3 Screen - Particle Effects Demo implementation
#include "screen-debug3.h"
#include "raylib.h"
#include "../util/util-global.h"
#include "../managers/managers-screen.h"
#include "../managers/managers-screen_state.h"
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define MAX_PARTICLES 200

typedef struct {
    Vector2 position;
    Vector2 velocity;
    float life;
    float maxLife;
    Color color;
    float size;
} Particle;

static Particle particles[MAX_PARTICLES];
static float animTime = 0.0f;
static Vector2 mousePos = {0};

void Debug3ScreenInit(void) {
    printf("Initializing Debug3 Screen - Particle Effects Demo...\n");
    
    animTime = 0.0f;
    mousePos = (Vector2){SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2};
    
    // Initialize particles
    for (int i = 0; i < MAX_PARTICLES; i++) {
        particles[i].life = 0.0f;
        particles[i].maxLife = 0.0f;
        particles[i].position = (Vector2){0, 0};
        particles[i].velocity = (Vector2){0, 0};
        particles[i].color = WHITE;
        particles[i].size = 1.0f;
    }
}

static void SpawnParticle(Vector2 position) {
    // Find a dead particle to reuse
    for (int i = 0; i < MAX_PARTICLES; i++) {
        if (particles[i].life <= 0.0f) {
            particles[i].position = position;
            
            // Random velocity
            float angle = (float)(rand() % 360) * DEG2RAD;
            float speed = 50.0f + (rand() % 100);
            particles[i].velocity.x = cosf(angle) * speed;
            particles[i].velocity.y = sinf(angle) * speed - 100.0f; // Gravity effect
            
            particles[i].life = 2.0f + ((float)(rand() % 100) / 100.0f);
            particles[i].maxLife = particles[i].life;
            
            // Random color
            Color colors[] = {RED, ORANGE, YELLOW, GREEN, BLUE, PURPLE, VIOLET, PINK, GOLD};
            particles[i].color = colors[rand() % 9];
            particles[i].size = 2.0f + ((float)(rand() % 100) / 50.0f);
            break;
        }
    }
}

void Debug3ScreenUpdate(float deltaTime) {
    animTime += deltaTime;
    mousePos = GetMousePosition();
    
    // Spawn particles at mouse position or automatically
    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) || sinf(animTime * 3.0f) > 0.8f) {
        Vector2 spawnPos = mousePos;
        if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            spawnPos.x = SCREEN_WIDTH / 2 + sinf(animTime * 2.0f) * 200.0f;
            spawnPos.y = SCREEN_HEIGHT / 2 + cosf(animTime * 1.5f) * 150.0f;
        }
        
        for (int i = 0; i < 5; i++) {
            SpawnParticle(spawnPos);
        }
    }
    
    // Update particles
    for (int i = 0; i < MAX_PARTICLES; i++) {
        if (particles[i].life > 0.0f) {
            particles[i].life -= deltaTime;
            particles[i].position.x += particles[i].velocity.x * deltaTime;
            particles[i].position.y += particles[i].velocity.y * deltaTime;
            
            // Apply gravity
            particles[i].velocity.y += 200.0f * deltaTime;
            
            // Apply air resistance
            particles[i].velocity.x *= 0.99f;
            particles[i].velocity.y *= 0.99f;
        }
    }
    
    // Navigation
    if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_BACKSPACE)) {
        SetCurrentScreenGlobal(SCREEN_STATE_INIT);
    } else if (IsKeyPressed(KEY_ONE)) {
        SetCurrentScreenGlobal(SCREEN_STATE_DEBUG1);
    } else if (IsKeyPressed(KEY_TWO)) {
        SetCurrentScreenGlobal(SCREEN_STATE_DEBUG2);
    } else if (IsKeyPressed(KEY_FOUR)) {
        SetCurrentScreenGlobal(SCREEN_STATE_DEBUG4);
    }
}

void Debug3ScreenDraw(void) {
    ClearBackground(BLACK);
    
    // Draw animated background
    for (int i = 0; i < 20; i++) {
        float alpha = sinf(animTime + i * 0.3f) * 0.3f + 0.7f;
        Color bgColor = Fade(DARKBLUE, alpha * 0.2f);
        DrawCircle(i * 50, (int)(100 + sinf(animTime + i) * 50), 30, bgColor);
    }
    
    // Draw particles
    for (int i = 0; i < MAX_PARTICLES; i++) {
        if (particles[i].life > 0.0f) {
            float alpha = particles[i].life / particles[i].maxLife;
            Color color = Fade(particles[i].color, alpha);
            float size = particles[i].size * alpha;
            
            DrawCircleV(particles[i].position, size, color);
            
            // Draw a smaller bright core
            DrawCircleV(particles[i].position, size * 0.5f, Fade(WHITE, alpha * 0.8f));
        }
    }
    
    // Draw mouse cursor effect
    DrawCircleV(mousePos, 20 + sinf(animTime * 5.0f) * 5, Fade(YELLOW, 0.3f));
    DrawCircleV(mousePos, 10, Fade(WHITE, 0.6f));
    
    // UI
    DrawText("PARTICLE EFFECTS DEMO", 10, 10, 20, WHITE);
    DrawText("ESC/Backspace - Back to Menu", 10, SCREEN_HEIGHT - 60, 16, LIGHTGRAY);
    DrawText("1/2/4 - Other Screens", 10, SCREEN_HEIGHT - 40, 16, LIGHTGRAY);
    DrawText("Hold LEFT CLICK to spawn particles!", 10, SCREEN_HEIGHT - 20, 16, YELLOW);
    
    DrawText(TextFormat("Particles: %d", MAX_PARTICLES), SCREEN_WIDTH - 150, 10, 16, GREEN);
}

void Debug3ScreenUnload(void) {
    printf("Unloading Debug3 Screen\n");
}