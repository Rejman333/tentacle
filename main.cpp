#include "joints/joint3D.h"
#include <vector>
#include <cmath>



constexpr int screen_width = 1200;
constexpr int screen_height = 850;
constexpr float mouse_sensitivity = 0.7;

int main() {

    Camera3D camera = { 0 };
    camera.position = (Vector3){ 10.0f, 10.0f, 10.0f }; // Camera position
    camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };      // Camera looking at point
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };          // Camera up vector (rotation towards target)
    camera.fovy = 45.0f;                                // Camera field-of-view Y
    camera.projection = CAMERA_PERSPECTIVE;             // Camera projection type


    JointChain joint_chain;
    joint_chain.start_pos = {0, 0, 0};
    joint_chain.end_pos =  {10, 10, 0};


    for (int i = 0; i < 4; ++i) {
        float l = 20 - 4*i;
        joint_chain.joints.push_back({0,l,20, PI/1.5, -PI/1.5});
    }


    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(screen_width, screen_height, "Tentacles Demo");

    DisableCursor();
    SetTargetFPS(60);



    while (!WindowShouldClose()) {
        UpdateCamera(&camera, CAMERA_FREE);

        float t = GetTime();    // raylibowy zegar

        joint_chain.end_pos = {
            sinf(t) * 10.0f,      // rusza się lewo-prawo
            10.0f + cosf(t*1.5f), // góra-dół
            cosf(t) * 2.0f       // przód-tył
        };

        joint_chain.update();

        if (IsKeyPressed(KEY_Z)) camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };
        BeginDrawing();

        ClearBackground(RAYWHITE);

        BeginMode3D(camera);

        DrawGrid(100, 1.0f);
        joint_chain.draw();

        EndMode3D();

        DrawRectangle( 10, 10, 320, 93, Fade(SKYBLUE, 0.5f));
        DrawRectangleLines( 10, 10, 320, 93, BLUE);

        DrawText("Free camera default controls:", 20, 20, 10, BLACK);
        DrawText("- Mouse Wheel to Zoom in-out", 40, 40, 10, DARKGRAY);
        DrawText("- Mouse Wheel Pressed to Pan", 40, 60, 10, DARKGRAY);
        DrawText("- Z to zoom to (0, 0, 0)", 40, 80, 10, DARKGRAY);

        DrawFPS(screen_width - 100, 10);

        EndDrawing();
        //----------------------------------------------------------------------------------
    }
    CloseWindow();
    return 0;
}

