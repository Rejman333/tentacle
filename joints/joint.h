#pragma once
#include <vector>

#include "raylib.h"

#define JOINT_RADIUS 20
#define JOINT_COLOR BLACK

struct Joint {
    float angle;
    float length;
    float width;

    float max_angle{PI};
    Vector2 pos{0,0};
    Vector2 direction{0,-1};
    Vector2 max_angle_poz_right {0,0};
    Vector2 max_angle_poz_left {0,0};
};


struct JointChain {
    Vector2 start_pos;
    Vector2 end_pos;
    std::vector<Joint> joints;

    void update();

    void draw();

    void FReach();
    void BReach();
};