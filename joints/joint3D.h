#pragma once
#include <vector>
#include "raylib.h"

#define JOINT_RADIUS 1.2
#define JOINT_COLOR BLACK

struct Joint {
    float angle;
    float length;
    float width;

    float max_angle{PI};
    float min_angle{-PI};
    Vector3 pos{0,0, 0};
    Vector3 direction{0,-1, 0};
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