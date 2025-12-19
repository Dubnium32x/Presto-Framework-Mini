// Init Screen - Welcome/Title screen implementation
#include "screen-init.h"
#include "raylib.h"
#include "../util/util-global.h"
#include "../managers/managers-screen.h"
#include "../managers/managers-screen_state.h"
#include <stdio.h>

static float titleTime = 0.0f;
static float fadeAlpha = 0.0f;
static bool titleShown = false;

void InitScreenInit(void) {
    printf("Initializing Init Screen...\n");
    titleTime = 0.0f;
    fadeAlpha = 0.0f;
    titleShown = false;
}

void InitScreenUpdate(float deltaTime) {
    titleTime += deltaTime;
    
    // Fade in effect
    if (titleTime < 2.0f) {
        fadeAlpha = titleTime / 2.0f;
    } else {
        fadeAlpha = 1.0f;
        titleShown = true;
    }
    
    // Switch to next screen on any key press after title is shown
    if (titleShown && IsKeyPressed(KEY_SPACE)) {
        SetCurrentScreenGlobal(SCREEN_STATE_DEBUG1);
    } else if (titleShown && IsKeyPressed(KEY_ONE)) {
        SetCurrentScreenGlobal(SCREEN_STATE_DEBUG1);
    } else if (titleShown && IsKeyPressed(KEY_TWO)) {
        SetCurrentScreenGlobal(SCREEN_STATE_DEBUG2);
    } else if (titleShown && IsKeyPressed(KEY_THREE)) {
        SetCurrentScreenGlobal(SCREEN_STATE_DEBUG3);
    } else if (titleShown && IsKeyPressed(KEY_FOUR)) {
        SetCurrentScreenGlobal(SCREEN_STATE_DEBUG4);
    }
}

void InitScreenDraw(void) {
    ClearBackground(DARKBLUE);
    
    // Draw title with fade effect
    Color titleColor = Fade(WHITE, fadeAlpha);
    Color subtitleColor = Fade(LIGHTGRAY, fadeAlpha);
    
    DrawText("PRESTO FRAMEWORK MINI", 200, 150, 40, titleColor);
    DrawText(GAME_VERSION, 360, 200, 20, subtitleColor);
    
    if (titleShown) {
        // Draw menu options
        DrawText("Press number keys to switch screens:", 220, 280, 20, LIGHTGRAY);
        DrawText("1 - 2D Graphics Demo", 270, 320, 16, GREEN);
        DrawText("2 - 3D World Demo", 280, 340, 16, BLUE);
        DrawText("3 - Particle Effects", 270, 360, 16, PURPLE);
        DrawText("4 - Input Demo", 290, 380, 16, YELLOW);
        DrawText("SPACE - Next Screen", 270, 410, 16, WHITE);
    }
    
    // Draw floating animation
    if (titleShown) {
        float pulse = sinf(titleTime * 2.0f) * 10.0f;
        DrawCircle(100 + pulse, 200, 20, Fade(YELLOW, 0.7f));
        DrawCircle(700 - pulse, 300, 15, Fade(PINK, 0.7f));
    }
}

void InitScreenUnload(void) {
    printf("Unloading Init Screen\n");
}