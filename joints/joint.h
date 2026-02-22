#pragma once
#include "raylib.h"

#define JOINT_RADIUS 20
#define JOINT_WIDTH 20
#define JOINT_COLOR BLACK

static const float MAX_ANGLE_RAD = 70.0f * DEG2RAD;
static const float MIN_ANGLE_RAD = -70.0f * DEG2RAD;


typedef struct {
    Vector2 *joints_positions;
    Vector2 *joints_goal;
    float *joints_min_angles;
    float *joints_max_angles;
    float *joints_lengths;
    int joint_count;
    Vector2 joints_start_position;
    float width;
} Joints;

void JointsInitialize(Joints *j, int joints_count, const float *lengths, Vector2 start_point);

void JointsDelete(Joints *j);

void JointsDraw(const Joints *j);

void JointsFABRIK(Joints *j, const Vector2 target);
