#include <algorithm>
#include <iostream>
#include <array>
#include <cmath>
#include <vector>

#include "raylib.h"

constexpr int screen_width = 1200;
constexpr int screen_height = 850;

void update_tentacle(std::array<Vector2, 10> &tentacle, float k, float omega) {
    float t = GetTime();
    float local_waviness = 1;
    for (size_t i = 1; i < tentacle.size(); i++) {
        float y = local_waviness * std::sin(k * i - omega * t);
        float x = local_waviness * std::sin(k * i - omega * t);
        tentacle[i].y = y + screen_height / 2.0f;
        tentacle[i].x = x + screen_width / 2.0f;
        local_waviness++;
    }
}

void draw_tentacle(const std::array<Vector2, 10> &tentacle) {
    for (size_t i = 0; i < tentacle.size(); i++) {
        DrawCircleV(tentacle[i], 10, RED);
        if (i > 0) {
            DrawLineEx(tentacle[i - 1], tentacle[i], 5,BLACK);
        }
    }
}

float wrap_angle(float a) {
    a = fmodf(a + PI, 2 * PI);
    if (a < 0) a += 2 * PI;
    return a - PI;
}

float hard_clamp(const float angle) {
    return std::clamp(angle, -PI / 4, PI / 4);
}

float soften_clamp(float angle, float min_angle = -PI / 4, float max_angle = PI / 4 , float stiffness = 0.3f) {
    if (angle < min_angle) {
        float diff = min_angle - angle;
        angle += diff * stiffness;
    }
    else if (angle > max_angle) {
        float diff = angle - max_angle;
        angle -= diff * stiffness;
    }
    return angle;
}

struct Joint {
    float length;
    float angle;
    float size;
};

struct JointChain {
    Vector2 start_location{};
    std::vector<Joint> joints;
    std::vector<float> rest_angle;

    void update_joints(float k, float omega) {
        float t = GetTime();
        float amplitude = 0.1f; // w radianach
        for (size_t i = 0; i < joints.size(); ++i) {
            // a nie i < 1 :)
            float phase = k * i - omega * t; // fala wzdłuż łańcucha
            float offset = amplitude * sinf(phase);
            joints[i].angle = rest_angle[i] + offset;
            amplitude += 0.05f;
        }
    }
};

void DrawFilledConvexPolygon(const std::vector<Vector2> &pts, Color color) {
    if (pts.size() < 3) return;

    for (size_t i = 0; i < pts.size() - 2; i++) {
        DrawTriangle(pts[i], pts[i + 1], pts[i + 2], color);
    }
    for (size_t i = 0; i < pts.size() - 2; i++) {
        DrawTriangle(pts[i + 1], pts[i], pts[i + 2], color);
    }
}

std::vector<Vector2> MakePolygonZipper(const std::vector<Vector2> &line1,
                                       const std::vector<Vector2> &line2) {
    std::vector<Vector2> poly;
    size_t n = std::min(line1.size(), line2.size());

    for (size_t i = 0; i < n; i++) {
        poly.push_back(line1[i]);
        poly.push_back(line2[i]);
    }

    return poly;
}

int main() {
    float wave_cycles_per_second = 1;
    // How many times the wave repeats per second (Hz). Example: 0.5 -> one cycle every 2 seconds.
    float omega = 2 * PI * wave_cycles_per_second; // Angular frequency (radians per second), used in sin/cos functions.
    float k = 2 * PI / 8; // Wave number: controls the wavelength in segments. Here the wave repeats every 8 segments.


    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(screen_width, screen_height, "Tentacles Demo");
    SetTargetFPS(60);

    Vector2 start = {screen_width / 2.0f, screen_height / 2.0f};
    int selected_joint = 0;
    JointChain joint_chain;
    joint_chain.start_location = {start};
    for (int i = 1; i < 13; ++i) {
        const float size = 60 - i * 5.f;
        const float length = 80 - i * 5.f;
        joint_chain.joints.push_back({length, 0, size});
        joint_chain.rest_angle.push_back({});
    }


    std::vector<Vector2> points_after_rotation;
    points_after_rotation.resize(joint_chain.joints.size());
    points_after_rotation[0] = joint_chain.start_location;


    while (!WindowShouldClose()) {
        if (IsKeyDown(KEY_D))
            joint_chain.start_location.x += 5.f;
        if (IsKeyDown(KEY_A))
            joint_chain.start_location.x -= 5.f;
        if (IsKeyDown(KEY_W))
            joint_chain.start_location.y -= 5.f;
        if (IsKeyDown(KEY_S))
            joint_chain.start_location.y += 5.f;


        if (IsKeyPressed(KEY_RIGHT))
            selected_joint = std::min(selected_joint + 1, (int) joint_chain.joints.size() - 1);

        if (IsKeyPressed(KEY_LEFT))
            selected_joint = std::max(selected_joint - 1, 0);

        if (IsKeyDown(KEY_UP))
            joint_chain.rest_angle[selected_joint] = soften_clamp(wrap_angle(
                joint_chain.rest_angle[selected_joint] - 0.05f));
        if (IsKeyDown(KEY_DOWN))
            joint_chain.rest_angle[selected_joint] = soften_clamp(wrap_angle(
                joint_chain.rest_angle[selected_joint] + 0.05f));


        joint_chain.update_joints(k, omega);

        Vector2 p = joint_chain.start_location; // baza
        float theta = 0.0f;

        points_after_rotation[0] = p;
        for (size_t i = 1; i < joint_chain.joints.size(); ++i) {
            theta += joint_chain.joints[i - 1].angle;

            p.x += joint_chain.joints[i - 1].length * cosf(theta);
            p.y += joint_chain.joints[i - 1].length * sinf(theta);

            points_after_rotation[i] = p;
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        for (int i = 0; i < points_after_rotation.size(); ++i) {
            Color color = (i == selected_joint) ? YELLOW : BLACK;
            DrawCircleV(points_after_rotation[i], joint_chain.joints[i].size, color);

            if (i != points_after_rotation.size() - 1) {
                DrawLineEx(points_after_rotation[i], points_after_rotation[i + 1], 5,BLUE);
                if (i == selected_joint) DrawCircleLinesV(points_after_rotation[i], joint_chain.joints[i].length, RED);
            };
        }

        theta = 0.0f;

        std::vector<Vector2> line_1;
        std::vector<Vector2> line_2;

        for (size_t i = 0; i < joint_chain.joints.size(); ++i) {
            theta += joint_chain.joints[i].angle;

            Vector2 point1(joint_chain.joints[i].size * cos(theta + PI / 2) + points_after_rotation[i].x,
                           joint_chain.joints[i].size * sin(theta + PI / 2) + points_after_rotation[i].y);
            Vector2 point2(joint_chain.joints[i].size * -cos(theta + PI / 2) + points_after_rotation[i].x,
                           joint_chain.joints[i].size * -sin(theta + PI / 2) + points_after_rotation[i].y);

            // DrawCircleV(point1, 5.f,GREEN);
            // DrawCircleV(point2, 5.f,RED);
            line_1.push_back(point1);
            line_2.push_back(point2);
        }

        for (int i = 0; i < line_1.size() - 1; ++i) {
            DrawLineEx(line_1[i], line_1[i + 1], 5, BLUE);
            DrawLineEx(line_2[i], line_2[i + 1], 5, BLUE);
        }
        std::vector<Vector2> polygon = MakePolygonZipper(line_1, line_2);
        //DrawFilledConvexPolygon(polygon,BLUE);

        DrawFPS(10, 10);
        EndDrawing();
    }

    CloseWindow();

    return 0;
}
