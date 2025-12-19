// Debug1 Screen - 2D Graphics Demo implementation
#include "screen-debug1.h"
#include "raylib.h"
#include "../util/util-global.h"
#include "../managers/managers-screen.h"
#include "../managers/managers-screen_state.h"
#include <stdio.h>
#include <math.h>

static float animTime = 0.0f;
static Vector2 ballPos = {400, 225};
static Vector2 ballVel = {200, 150};
static Color rainbowColors[7] = {RED, ORANGE, YELLOW, GREEN, BLUE, PURPLE, VIOLET};
static int colorIndex = 0;

void Debug1ScreenInit(void) {
    printf("Initializing Debug1 Screen - 2D Graphics Demo...\n");
    animTime = 0.0f;
    ballPos = (Vector2){400, 225};
    ballVel = (Vector2){200, 150};
    colorIndex = 0;
}

void Debug1ScreenUpdate(float deltaTime) {
    animTime += deltaTime;
    
    // Bouncing ball physics
    ballPos.x += ballVel.x * deltaTime;
    ballPos.y += ballVel.y * deltaTime;
    
    // Bounce off walls
    if (ballPos.x <= 25 || ballPos.x >= SCREEN_WIDTH - 25) {
        ballVel.x *= -1;
        colorIndex = (colorIndex + 1) % 7;
    }
    if (ballPos.y <= 25 || ballPos.y >= SCREEN_HEIGHT - 25) {
        ballVel.y *= -1;
        colorIndex = (colorIndex + 1) % 7;
    }
    
    // Navigation
    if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_BACKSPACE)) {
        SetCurrentScreenGlobal(SCREEN_STATE_INIT);
    } else if (IsKeyPressed(KEY_TWO)) {
        SetCurrentScreenGlobal(SCREEN_STATE_DEBUG2);
    } else if (IsKeyPressed(KEY_THREE)) {
        SetCurrentScreenGlobal(SCREEN_STATE_DEBUG3);
    } else if (IsKeyPressed(KEY_FOUR)) {
        SetCurrentScreenGlobal(SCREEN_STATE_DEBUG4);
    }
}

void Debug1ScreenDraw(void) {
    ClearBackground(BLACK);
    
    // Draw animated background gradient
    for (int i = 0; i < SCREEN_HEIGHT; i += 2) {
        float factor = (float)i / SCREEN_HEIGHT;
        Color gradColor = {
            (unsigned char)(30 + 20 * sinf(animTime + factor * 3.14f)),
            (unsigned char)(20 + 15 * cosf(animTime * 0.7f + factor * 2.0f)),
            (unsigned char)(40 + 30 * sinf(animTime * 0.5f + factor * 1.5f)),
            255
        };
        DrawRectangle(0, i, SCREEN_WIDTH, 2, gradColor);
    }
    
    // Draw bouncing ball
    DrawCircleV(ballPos, 25, rainbowColors[colorIndex]);
    DrawCircleV(ballPos, 20, Fade(WHITE, 0.8f));
    DrawCircleV(ballPos, 15, rainbowColors[colorIndex]);
    
    // Draw animated shapes
    int centerX = SCREEN_WIDTH / 2;
    int centerY = SCREEN_HEIGHT / 2;
    
    // Rotating triangles
    for (int i = 0; i < 8; i++) {
        float angle = animTime * 2.0f + (i * PI / 4);
        Vector2 pos = {
            centerX + cosf(angle) * 150,
            centerY + sinf(angle) * 100
        };
        DrawCircleV(pos, 8, Fade(rainbowColors[i % 7], 0.7f));
    }
    
    // Pulsing rectangles
    float pulseSize = 40 + 20 * sinf(animTime * 3.0f);
    DrawRectangle(50, 50, (int)pulseSize, (int)pulseSize, Fade(YELLOW, 0.6f));
    DrawRectangle(SCREEN_WIDTH - 90, 50, (int)pulseSize, (int)pulseSize, Fade(PINK, 0.6f));
    
    // UI
    DrawText("2D GRAPHICS DEMO", 10, 10, 20, WHITE);
    DrawText("ESC/Backspace - Back to Menu", 10, SCREEN_HEIGHT - 60, 16, LIGHTGRAY);
    DrawText("2/3/4 - Other Screens", 10, SCREEN_HEIGHT - 40, 16, LIGHTGRAY);
    DrawText("Watch the bouncing ball change colors!", 10, SCREEN_HEIGHT - 20, 16, GREEN);
}

void Debug1ScreenUnload(void) {
    printf("Unloading Debug1 Screen\n");
}