#include "joints/joint3D.h"
#include <cstdio>

#include "raymath.h"

constexpr int WORLD_W = 2560;
constexpr int WORLD_H = 1440;

constexpr int UI_W = 1920;
constexpr int UI_H = 1080;

constexpr int WINDOW_W = 1920;
constexpr int WINDOW_H = 1080;

constexpr float UI_SCALE_BOOST = 1.20f;

constexpr int uiFontSmall = 20;
constexpr int uiFontTitle = 22;

inline float Minf(float a, float b) { return (a < b) ? a : b; }

void draw_word() {
    DrawGrid(20, 2.0f);
    float thickness = 0.015f;
    float length = 20.0f;
    DrawCylinderEx(
        {-length, 0, 0}, {length, 0, 0},
        thickness, thickness,
        12, RED
    );

    DrawCylinderEx(
        {0, -length, 0}, {0, length, 0},
        thickness, thickness,
        12, GREEN
    );

    DrawCylinderEx(
        {0, 0, -length}, {0, 0, length},
        thickness, thickness,
        12, BLUE
    );
}


int main() {
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(WINDOW_W, WINDOW_H, "Tentacles Demo");
    SetTargetFPS(60);
    DisableCursor();

    Camera3D camera = {0};
    camera.position = {10.0f, 10.0f, 10.0f};
    camera.target = {0.0f, 0.0f, 0.0f};
    camera.up = {0.0f, 1.0f, 0.0f};
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    RenderTexture2D worldRT = LoadRenderTexture(WORLD_W, WORLD_H);
    RenderTexture2D uiRT = LoadRenderTexture(UI_W, UI_H);

    SetTextureFilter(worldRT.texture, TEXTURE_FILTER_BILINEAR);
    SetTextureFilter(uiRT.texture, TEXTURE_FILTER_BILINEAR);


    const float sw = (float) GetScreenWidth();
    const float sh = (float) GetScreenHeight();

    const float worldScale = Minf(sw / (float) WORLD_W, sh / (float) WORLD_H);
    const float worldDestW = (float) WORLD_W * worldScale;
    const float worldDestH = (float) WORLD_H * worldScale;
    const float worldOffX = (sw - worldDestW) * 0.5f;
    const float worldOffY = (sh - worldDestH) * 0.5f;

    const float uiScaleToWorld = (worldDestW / (float) UI_W) * UI_SCALE_BOOST;

    const float uiDestW = (float) UI_W * uiScaleToWorld;
    const float uiDestH = (float) UI_H * uiScaleToWorld;

    const float uiOffX = worldOffX;
    const float uiOffY = worldOffY;

    JointChain joint_chain;
    for (int i = 0; i < 4; ++i) {
        joint_chain.joints.emplace_back(3.0);
    }

    joint_chain.init();

    Vector3 target {0,0, 5};

    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_F11)) ToggleFullscreen();
        if (IsKeyPressed(KEY_O)) camera.target = {0.0f, 0.0f, 0.0f};

        if (IsKeyDown(KEY_LEFT_SHIFT)) {
            if (IsKeyDown(KEY_X)) target.x -= 0.06;
            if (IsKeyDown(KEY_Y)) target.y -= 0.06;
            if (IsKeyDown(KEY_Z)) target.z -= 0.06;
        } else {
            if (IsKeyDown(KEY_X)) target.x += 0.06;
            if (IsKeyDown(KEY_Y)) target.y += 0.06;
            if (IsKeyDown(KEY_Z)) target.z += 0.06;
        }


        UpdateCamera(&camera, CAMERA_FREE);

        joint_chain.update(target);

        BeginTextureMode(worldRT);
        ClearBackground(BLACK);
        BeginMode3D(camera);

        draw_word();
        joint_chain.draw();

        DrawCube(target,2,2,2, WHITE);

        EndMode3D();
        EndTextureMode();

        BeginTextureMode(uiRT);
        ClearBackground((Color){0, 0, 0, 0});


        DrawRectangle(10, 10, 520, 130, Fade(SKYBLUE, 0.55f));
        DrawRectangleLines(10, 10, 520, 130, BLUE);

        DrawText("Free camera default controls:", 20, 20, uiFontTitle, WHITE);
        DrawText("- Mouse Wheel to Zoom in-out", 30, 50, uiFontSmall, RAYWHITE);
        DrawText("- Mouse Wheel Pressed to Pan", 30, 75, uiFontSmall, RAYWHITE);
        DrawText("- Z to zoom to (0, 0, 0)", 30, 100, uiFontSmall, RAYWHITE);

        DrawFPS(UI_W - 400, 10);
        EndTextureMode();

        BeginDrawing();
        ClearBackground(BLACK);

        DrawTexturePro(
            worldRT.texture,
            {0, 0, (float) WORLD_W, -(float) WORLD_H},
            {worldOffX, worldOffY, worldDestW, worldDestH},
            {0, 0}, 0.0f, WHITE
        );

        DrawTexturePro(
            uiRT.texture,
            {0, 0, (float) UI_W, -(float) UI_H},
            {uiOffX, uiOffY, uiDestW, uiDestH},
            {0, 0}, 0.0f, WHITE
        );
        EndDrawing();
    }

    UnloadRenderTexture(uiRT);
    UnloadRenderTexture(worldRT);
    CloseWindow();
    return 0;
}
