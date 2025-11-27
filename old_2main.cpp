#include "joints/joint.h"


constexpr int screen_width = 1200;
constexpr int screen_height = 850;

int main() {
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(screen_width, screen_height, "Tentacles Demo");
    SetTargetFPS(60);

    JointChain joint_chain;
    joint_chain.start_pos = {screen_width / 2.f, screen_height * 0.9f};
    joint_chain.end_pos =  {screen_width / 2.f, screen_height * 0.1f};


    for (int i = 0; i < 5; ++i) {
        float l = 140 - 20*i;
        joint_chain.joints.push_back({0,l,20, PI/1.5, -PI/1.5});
    }

    while (!WindowShouldClose()) {

        joint_chain.end_pos = GetMousePosition();

        joint_chain.update();

        BeginDrawing();
        ClearBackground(RAYWHITE);

        joint_chain.draw();

        DrawFPS(10, 10);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
