#include <cstdio>

#include "joints/joint.h"
#include "raymath.h"

constexpr int screen_width = 1200;
constexpr int screen_height = 850;

Vector2 my_vector_calculator(Vector2 vec1, Vector2 vec2, float max_angle) {
    Vector2 v1_norm = Vector2Normalize(vec1);
    Vector2 v2_norm = Vector2Normalize(vec2);

    float cos0 = Vector2DotProduct(v1_norm, v2_norm);
    printf("CrossProduct: %f\n", cos0);

    float angle_rad = acos(cos0);
    printf("Angle Rad: %f\n", angle_rad);

    float angle = angle_rad * 180 / PI;
    printf("Angle: %f\n", angle);

    printf("Max angle: %f\n", max_angle * 180 / PI);


    float cross = v1_norm.x * v2_norm.y - v1_norm.y * v2_norm.x;
    float sign = (cross >= 0.0f) ? 1.0f : -1.0f;

    Vector2 v3;
    if (angle_rad <= max_angle && sign == 1.0) {
        printf("We are good, angle is good!\n");
        v3 = v2_norm;
    } else {
        v3 = Vector2Rotate(v1_norm, max_angle);
        printf("Nev vector [%f, %f]\n", v3.x, v3.y);
    }

    return v3;
}

int main() {
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(screen_width, screen_height, "Tentacles Demo");
    SetTargetFPS(60);

    JointChain joint_chain;
    joint_chain.start_pos = {screen_width / 2.f, screen_height * 0.9f};
    joint_chain.end_pos = {screen_width / 2.f, screen_height * 0.1f};


    for (int i = 0; i < 5; ++i) {
        float l = 140 - 20 * i;
        joint_chain.joints.push_back({0, l, 20, PI / 1.5, -PI / 1.5});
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
