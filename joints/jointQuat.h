#pragma once
#include "raylib.h"
#include "raymath.h"


struct Joint {
    Vector3 pos{0, 0, 0};
    Quaternion quaternion = QuaternionIdentity();
    float yawZ = 0.0f;      // rad
    float yawY = 0.0f;      //rad
    float pitchX = 0.0f;    // rad
};

void joint_update(Joint &joint, float dt);

void joint_draw(const Joint &joint, const float radius, const Color color);

void joint_draw_rotation_axis(const Joint &joint, float axisLen);
