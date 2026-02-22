#include <stdio.h>

#include "joints/joint.h"
#include "raymath.h"
#include "helpers/draw_helpers.h"

int screen_width = 1200;
int screen_height = 850;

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
    SetTargetFPS(100);

    Joints joints;
    Vector2 starting_point_for_joints = {(float) screen_width / 2.f, (float) screen_height * 0.8f};
    float lengths[5];
    const int starting_joint_count = sizeof(lengths) / sizeof(lengths[0]);
    float max_length = 100.f;
    float step = max_length / (float) starting_joint_count;
    for (int i = 0; i < starting_joint_count; i++) {
        lengths[i] = (max_length - (float) i * step);
    }

    JointsInitialize(&joints, starting_joint_count, lengths, starting_point_for_joints);

    Vector2 target = {};
    while (!WindowShouldClose()) {
        if (!IsKeyDown(KEY_SPACE)) {
            target = GetMousePosition();
        }

        JointsFABRIK(&joints, target);

        BeginDrawing();
        ClearBackground(RAYWHITE);

        JointsDraw(&joints);
        TargetDraw(target);

        DrawFPS(10, 10);
        EndDrawing();
    }

    JointsDelete(&joints);
    CloseWindow();
    return 0;


    // printf("Angle: %f\n", Vector2Angle({0, 1},{1,0}));
    // printf("Angle: %f\n", Vector2Angle({0, 1},{-1,0}));
    // return 0;
}
