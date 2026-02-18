#pragma once
#include <vector>
#include "raylib.h"

struct Joint
{
    Vector3 p {0,0,0};
    float len = 0.0f;
    float radius = 1.0f;

    float coneMax = DEG2RAD * 30.0f;
    Vector3 coneAxisWorld {0, 1, 0};
    bool pinned = false;

    void draw() const;
};

struct JointChain {
    Vector3 start_pos;
    Vector3 end_pos;
    std::vector<Joint> joints;

    void update();

    void draw();

    void FReach();
    void BReach();
};