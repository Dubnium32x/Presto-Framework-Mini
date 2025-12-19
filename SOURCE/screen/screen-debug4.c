// Debug4 Screen - Input Demo implementation
#include "screen-debug4.h"
#include "raylib.h"
#include "../util/util-global.h"
#include "../managers/managers-screen.h"
#include "../managers/managers-screen_state.h"
#include <stdio.h>
#include <string.h>
#include <math.h>

static Vector2 playerPos = {0};
static Vector2 mousePos = {0};
static float animTime = 0.0f;
static char inputBuffer[64] = "";
static int inputLength = 0;
static bool keys[512] = {0};
static char lastKeyPressed[32] = "";

void Debug4ScreenInit(void) {
    printf("Initializing Debug4 Screen - Input Demo...\n");
    
    playerPos = (Vector2){SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2};
    mousePos = (Vector2){0, 0};
    animTime = 0.0f;
    inputLength = 0;
    memset(inputBuffer, 0, sizeof(inputBuffer));
    memset(keys, 0, sizeof(keys));
    strcpy(lastKeyPressed, "None");
}

void Debug4ScreenUpdate(float deltaTime) {
    animTime += deltaTime;
    mousePos = GetMousePosition();
    
    // Player movement with WASD or Arrow Keys
    Vector2 movement = {0, 0};
    float speed = 200.0f;
    
    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) movement.y -= 1;
    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) movement.y += 1;
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) movement.x -= 1;
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) movement.x += 1;
    
    // Normalize diagonal movement
    if (movement.x != 0 && movement.y != 0) {
        movement.x *= 0.707f; // 1/sqrt(2)
        movement.y *= 0.707f;
    }
    
    playerPos.x += movement.x * speed * deltaTime;
    playerPos.y += movement.y * speed * deltaTime;
    
    // Keep player in bounds
    if (playerPos.x < 25) playerPos.x = 25;
    if (playerPos.x > SCREEN_WIDTH - 25) playerPos.x = SCREEN_WIDTH - 25;
    if (playerPos.y < 25) playerPos.y = 25;
    if (playerPos.y > SCREEN_HEIGHT - 25) playerPos.y = SCREEN_HEIGHT - 25;
    
    // Text input
    int key = GetCharPressed();
    while (key > 0) {
        if ((key >= 32) && (key <= 125) && (inputLength < (int)(sizeof(inputBuffer) - 1))) {
            inputBuffer[inputLength] = (char)key;
            inputBuffer[inputLength + 1] = '\0';
            inputLength++;
        }
        key = GetCharPressed();
    }
    
    // Handle backspace
    if (IsKeyPressed(KEY_BACKSPACE)) {
        if (inputLength > 0) {
            inputLength--;
            inputBuffer[inputLength] = '\0';
        }
    }
    
    // Track any key press for display
    for (int i = 0; i < 512; i++) {
        if (IsKeyPressed(i)) {
            switch(i) {
                case KEY_SPACE: strcpy(lastKeyPressed, "SPACE"); break;
                case KEY_ENTER: strcpy(lastKeyPressed, "ENTER"); break;
                case KEY_TAB: strcpy(lastKeyPressed, "TAB"); break;
                case KEY_BACKSPACE: strcpy(lastKeyPressed, "BACKSPACE"); break;
                case KEY_LEFT_SHIFT: strcpy(lastKeyPressed, "L_SHIFT"); break;
                case KEY_RIGHT_SHIFT: strcpy(lastKeyPressed, "R_SHIFT"); break;
                default:
                    if (i >= 65 && i <= 90) { // A-Z
                        snprintf(lastKeyPressed, sizeof(lastKeyPressed), "%c", i);
                    } else if (i >= 48 && i <= 57) { // 0-9
                        snprintf(lastKeyPressed, sizeof(lastKeyPressed), "%c", i);
                    } else {
                        snprintf(lastKeyPressed, sizeof(lastKeyPressed), "KEY_%d", i);
                    }
                    break;
            }
            break;
        }
    }
    
    // Navigation (but not if typing)
    if (IsKeyPressed(KEY_ESCAPE)) {
        SetCurrentScreenGlobal(SCREEN_STATE_INIT);
    } else if (IsKeyPressed(KEY_ONE) && inputLength == 0) {
        SetCurrentScreenGlobal(SCREEN_STATE_DEBUG1);
    } else if (IsKeyPressed(KEY_TWO) && inputLength == 0) {
        SetCurrentScreenGlobal(SCREEN_STATE_DEBUG2);
    } else if (IsKeyPressed(KEY_THREE) && inputLength == 0) {
        SetCurrentScreenGlobal(SCREEN_STATE_DEBUG3);
    }
}

void Debug4ScreenDraw(void) {
    ClearBackground(DARKGREEN);
    
    // Draw grid background
    for (int i = 0; i < SCREEN_WIDTH; i += 40) {
        DrawLine(i, 0, i, SCREEN_HEIGHT, Fade(LIGHTGRAY, 0.3f));
    }
    for (int i = 0; i < SCREEN_HEIGHT; i += 40) {
        DrawLine(0, i, SCREEN_WIDTH, i, Fade(LIGHTGRAY, 0.3f));
    }
    
    // Draw player (controllable square)
    float pulse = sinf(animTime * 4.0f) * 5.0f;
    DrawRectangle((int)playerPos.x - 25, (int)playerPos.y - 25, 50, 50, BLUE);
    DrawRectangle((int)playerPos.x - 20, (int)playerPos.y - 20, 40, 40, SKYBLUE);
    DrawCircleV(playerPos, 15 + pulse, Fade(WHITE, 0.7f));
    
    // Draw trail to mouse
    DrawLineEx(playerPos, mousePos, 3.0f, Fade(YELLOW, 0.5f));
    
    // Draw mouse position indicator
    DrawCircleV(mousePos, 10, RED);
    DrawCircleV(mousePos, 6, WHITE);
    
    // UI Panel
    DrawRectangle(10, 10, 300, 200, Fade(BLACK, 0.8f));
    DrawRectangleLines(10, 10, 300, 200, WHITE);
    
    DrawText("INPUT DEMO", 20, 20, 20, WHITE);
    DrawText(TextFormat("Player: (%.0f, %.0f)", playerPos.x, playerPos.y), 20, 50, 16, GREEN);
    DrawText(TextFormat("Mouse: (%.0f, %.0f)", mousePos.x, mousePos.y), 20, 70, 16, YELLOW);
    DrawText(TextFormat("Last Key: %s", lastKeyPressed), 20, 90, 16, ORANGE);
    
    // Mouse buttons
    const char* mouseText = "Mouse: ";
    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) mouseText = "Mouse: LEFT";
    else if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) mouseText = "Mouse: RIGHT";
    else if (IsMouseButtonDown(MOUSE_BUTTON_MIDDLE)) mouseText = "Mouse: MIDDLE";
    DrawText(mouseText, 20, 110, 16, PINK);
    
    // Text input area
    DrawRectangle(20, 140, 280, 30, WHITE);
    DrawRectangleLines(20, 140, 280, 30, BLACK);
    DrawText("Type here:", 20, 120, 16, LIGHTGRAY);
    DrawText(inputBuffer, 25, 150, 20, BLACK);
    
    // Cursor blink
    if ((int)(animTime * 2) % 2) {
        int cursorX = 25 + MeasureText(inputBuffer, 20);
        DrawLine(cursorX, 145, cursorX, 165, BLACK);
    }
    
    // Instructions
    DrawText("WASD/Arrows - Move", 20, 180, 14, LIGHTGRAY);
    
    // Bottom instructions
    DrawText("ESC - Back to Menu | 1/2/3 - Other Screens", 10, SCREEN_HEIGHT - 40, 16, LIGHTGRAY);
    DrawText("Move the blue square and type text!", 10, SCREEN_HEIGHT - 20, 16, BLUE);
}

void Debug4ScreenUnload(void) {
    printf("Unloading Debug4 Screen\n");
}