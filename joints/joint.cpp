#include "joint.h"

#include "raymath.h"


static Vector2 clamp_angle_normalized(Vector2 v1, Vector2 v2, float max_angle) {
    if (Vector2Angle(v1, v2) > max_angle) {
        float sign = (Vector2CrossProduct(v1, v2) >= 0.0f) ? 1.0f : -1.0f;
        return Vector2Rotate(v1, max_angle * sign);
    }
    return v2;
}

void JointChain::FReach()
{
    const int n = (int)joints.size();

    joints[n - 1].pos = end_pos;

    for (int i = n - 2; i >= 0; i--)
    {
        Vector2 direction = Vector2Subtract(joints[i].pos, joints[i + 1].pos);
        Vector2 direction_norm = Vector2Normalize(direction);

        // direction_norm = clamp_angle_normalized(
        //     Vector2Negate(joints[i].direction),
        //     direction_norm,
        //     joints[i].max_angle
        // );

        Vector2 step = Vector2Scale(direction_norm, joints[i].length);
        joints[i].pos = Vector2Add(joints[i + 1].pos, step);

        joints[i].direction = Vector2Negate(direction_norm);
    }
}

void JointChain::BReach()
{
    joints[0].pos = start_pos;

    for (int i = 0; i < joints.size() - 1; i++)
    {
        Vector2 direction = Vector2Subtract(joints[i + 1].pos, joints[i].pos);

        if (Vector2LengthSqr(direction) < 0.000001f)
        {
            direction = joints[i+1].direction;
        }

        Vector2 direction_norm = Vector2Normalize(direction);

        // clamp względem rodzica (często poprawniejsze)
        direction_norm = clamp_angle_normalized(
            joints[i].direction,
            direction_norm,
            joints[i].max_angle
        );

        direction = Vector2Scale(direction_norm, joints[i].length);

        joints[i + 1].pos = Vector2Add(joints[i].pos, direction);
        joints[i + 1].direction = direction_norm; // zawsze jednostkowy
    }
}


void JointChain::update() {
    float distance = Vector2Distance(joints[joints.size() - 1].pos, end_pos);
    if (distance > 0.1f) {
        FReach();
        //BReach();
    }
}


void JointChain::draw() {
    for (int i = 0; i < joints.size() - 1; ++i) {
        DrawLineEx(joints[i].pos, joints[i + 1].pos, joints[i].width,BLACK);
    }

    for (int i = 0; i < joints.size(); ++i) {
        DrawCircleV(joints[i].pos,JOINT_RADIUS, JOINT_COLOR);
        DrawCircleV(joints[i].pos,JOINT_RADIUS * 0.6, RAYWHITE);
    }

    for (int i = 0; i < joints.size() - 1; ++i) {
        Vector2 dir = Vector2Normalize(joints[i].direction);
        dir.x *= JOINT_RADIUS;
        dir.y *= JOINT_RADIUS;


        Vector2 max_angle_v = {
            dir.x * cosf(joints[i].max_angle) - dir.y * sinf(joints[i].max_angle),
            dir.x * sinf(joints[i].max_angle) + dir.y * cosf(joints[i].max_angle)
        };


        Vector2 min_angle_v = {
            dir.x * cosf(-joints[i].max_angle) - dir.y * sinf(-joints[i].max_angle),
            dir.x * sinf(-joints[i].max_angle) + dir.y * cosf(-joints[i].max_angle)
        };


        DrawLineEx(joints[i].pos, Vector2Add(joints[i].pos, max_angle_v), 2.f, GREEN);
        DrawLineEx(joints[i].pos, Vector2Add(joints[i].pos, min_angle_v), 2.f, GREEN);
    }


    DrawCircleLinesV(end_pos,JOINT_RADIUS, RED);
}
