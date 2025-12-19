// Debug2 Screen - 3D World Demo implementation
#include "screen-debug2.h"
#include "raylib.h"
#include "raymath.h"
#include "../util/util-global.h"
#include "../managers/managers-screen.h"
#include "../managers/managers-screen_state.h"
#include <stdio.h>
#include <math.h>

static Camera3D camera = {0};
static float animTime = 0.0f;
static Vector3 cubePositions[10];
static Color cubeColors[10];
static float cubeRotations[10];
static Vector3 cameraTarget = {0};

void Debug2ScreenInit(void) {
    printf("Initializing Debug2 Screen - 3D World Demo...\n");
    
    // Initialize camera
    camera.position = (Vector3){ 10.0f, 10.0f, 10.0f };
    camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;
    
    cameraTarget = camera.target;
    animTime = 0.0f;
    
    // Initialize cubes
    Color colors[] = {RED, ORANGE, YELLOW, GREEN, BLUE, PURPLE, VIOLET, PINK, GOLD, MAGENTA};
    for (int i = 0; i < 10; i++) {
        float angle = (i * 36.0f) * DEG2RAD;
        cubePositions[i] = (Vector3){
            cosf(angle) * 4.0f,
            sinf(i * 0.5f) * 2.0f,
            sinf(angle) * 4.0f
        };
        cubeColors[i] = colors[i];
        cubeRotations[i] = i * 36.0f;
    }
}

void Debug2ScreenUpdate(float deltaTime) {
    animTime += deltaTime;
    
    // Rotate camera around the scene
    float radius = 10.0f;
    camera.position.x = cosf(animTime * 0.5f) * radius;
    camera.position.z = sinf(animTime * 0.5f) * radius;
    camera.position.y = 8.0f + sinf(animTime * 0.3f) * 3.0f;
    
    // Update cube rotations
    for (int i = 0; i < 10; i++) {
        cubeRotations[i] += deltaTime * 50.0f * (i + 1);
        
        // Make cubes float up and down
        float baseY = sinf(i * 0.5f) * 2.0f;
        cubePositions[i].y = baseY + sinf(animTime * 2.0f + i) * 1.5f;
    }
    
    // Navigation
    if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_BACKSPACE)) {
        SetCurrentScreenGlobal(SCREEN_STATE_INIT);
    } else if (IsKeyPressed(KEY_ONE)) {
        SetCurrentScreenGlobal(SCREEN_STATE_DEBUG1);
    } else if (IsKeyPressed(KEY_THREE)) {
        SetCurrentScreenGlobal(SCREEN_STATE_DEBUG3);
    } else if (IsKeyPressed(KEY_FOUR)) {
        SetCurrentScreenGlobal(SCREEN_STATE_DEBUG4);
    }
}

void Debug2ScreenDraw(void) {
    ClearBackground(RAYWHITE);
    
    BeginMode3D(camera);
    
    // Draw 3D grid
    DrawGrid(20, 1.0f);
    
    // Draw animated cubes
    for (int i = 0; i < 10; i++) {
        Vector3 pos = cubePositions[i];
        
        // Draw cube with rotation
        DrawCubeV(pos, (Vector3){1.5f, 1.5f, 1.5f}, cubeColors[i]);
        DrawCubeWiresV(pos, (Vector3){1.5f, 1.5f, 1.5f}, BLACK);
    }
    
    // Draw a central larger cube that rotates
    Vector3 centerPos = {0, 2 + sinf(animTime * 2.0f) * 0.5f, 0};
    DrawCube(centerPos, 2.0f, 2.0f, 2.0f, GOLD);
    DrawCubeWires(centerPos, 2.0f, 2.0f, 2.0f, BLACK);
    
    // Draw some spheres orbiting around
    for (int i = 0; i < 5; i++) {
        float orbitAngle = animTime + (i * 72.0f * DEG2RAD);
        Vector3 spherePos = {
            cosf(orbitAngle) * 6.0f,
            3.0f + sinf(animTime * 3.0f + i) * 1.0f,
            sinf(orbitAngle) * 6.0f
        };
        DrawSphere(spherePos, 0.5f, cubeColors[i * 2]);
    }
    
    EndMode3D();
    
    // Draw 2D UI overlay
    DrawText("3D WORLD DEMO", 10, 10, 20, DARKBLUE);
    DrawText("ESC/Backspace - Back to Menu", 10, SCREEN_HEIGHT - 60, 16, DARKGRAY);
    DrawText("1/3/4 - Other Screens", 10, SCREEN_HEIGHT - 40, 16, DARKGRAY);
    DrawText("Floating cubes and orbiting spheres!", 10, SCREEN_HEIGHT - 20, 16, BLUE);
    
    // Show camera position
    DrawText(TextFormat("Camera: (%.1f, %.1f, %.1f)", 
             camera.position.x, camera.position.y, camera.position.z), 
             SCREEN_WIDTH - 250, 10, 16, DARKGREEN);
}

void Debug2ScreenUnload(void) {
    printf("Unloading Debug2 Screen\n");
}