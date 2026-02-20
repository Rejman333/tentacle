#pragma once
#include <vector>
#include "raylib.h"

struct Joint
{
    Vector3 position {0,0,0};
    float arm_length = 0.0f;
    float radius = 1.0f;

    float cone_max = DEG2RAD * 30.0f;
    Vector3 cone_axis_world {0, 1, 0};
    Vector3 direction {0, 1, 0};
    bool pinned = false;

    explicit Joint(const float arm_length) : arm_length(arm_length){};

    void draw() const;
};

struct JointChain {
    std::vector<Joint> joints;
    Vector3 starting_position = {0, 0, 0};

    float max_angular_speed = DEG2RAD * 180.0f;

    void update(Vector3 end_pos);
    void draw() const;
    void init();

    void FReach(Vector3 end_pos);
    void BReach();
};