#include "raylib.h"

constexpr int WINDOW_W = 1920;
constexpr int WINDOW_H = 1080;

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

    while (!WindowShouldClose()) {

        UpdateCamera(&camera, CAMERA_FREE);

        BeginDrawing();
        ClearBackground(BLACK);
        BeginMode3D(camera);
        DrawCube({0.,0,0.},1,1,1,WHITE);
        EndMode3D();
        EndDrawing();
    }
    CloseWindow();
    return 0;
}