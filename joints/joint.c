#include "joint.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "raymath.h"

void JointsInitialize(Joints *j, const int joints_count, const float *lengths,const Vector2 start_point) {

    printf("Initializing joints.\n"
       "Segments: %d.\n"
       "Start point (%f, %f).\n", joints_count, start_point.x, start_point.y);


    j->joint_count = joints_count;
    j->joints_start_position = start_point;

    j->joints_positions = malloc(sizeof(Vector2) * joints_count);
    j->joints_goal = calloc(joints_count, sizeof(Vector2));
    j->joints_min_angles = malloc(sizeof(float) * joints_count);
    j->joints_max_angles = malloc(sizeof(float) * joints_count);
    j->joints_lengths = malloc(sizeof(float) * joints_count);

    j->joints_positions[0] = j->joints_start_position;

    memcpy(j->joints_lengths, lengths,
           sizeof(float) * joints_count);

    for (int i = 1; i < joints_count; ++i) {
        const Vector2 prev_joint = j->joints_positions[i - 1];

        j->joints_positions[i] = (Vector2){
            prev_joint.x,
            prev_joint.y - j->joints_lengths[i - 1]
        };
    }

    for (int i = 0; i < joints_count; ++i) {
        j->joints_min_angles[i] = MIN_ANGLE_RAD;
        j->joints_max_angles[i] = MAX_ANGLE_RAD;
    }

}

void JointsDraw(const Joints *j) {
    for (int i = 1; i < j->joint_count; ++i) {
        DrawLineEx(j->joints_positions[i - 1], j->joints_positions[i], JOINT_WIDTH / 2., JOINT_COLOR);
    }

    for (int i = 0; i < j->joint_count; ++i) {
        DrawCircleV(j->joints_positions[i], JOINT_RADIUS, JOINT_COLOR);
        DrawCircleV(j->joints_positions[i], JOINT_RADIUS * 0.6, RAYWHITE);
    }

    // for (int i = 0; i < j->joint_count; ++i) {
    //
    //     Vector2 joint_orientation = {0, -j->joints_lengths[0]};
    //     if (i != 0) joint_orientation =  Vector2Subtract(j->joints_positions[i], j->joints_positions[i-1]);
    //
    //     const Vector2 min_target = Vector2Rotate(joint_orientation, j->joints_min_angles[i]);
    //     const Vector2 max_target = Vector2Rotate(joint_orientation, j->joints_max_angles[i]);
    //
    //     DrawLineEx(j->joints_positions[i], Vector2Add(min_target, j->joints_positions[i]), 3,DARKGREEN);
    //     DrawLineEx(j->joints_positions[i], Vector2Add(max_target, j->joints_positions[i]), 3,DARKGREEN);
    // }

    for (int i = 0; i < j->joint_count; ++i) {
        DrawCircleLinesV(j->joints_goal[i], 20,ORANGE);
    }
}

void JointsDelete(Joints *j) {
    free(j->joints_positions);
    free(j->joints_goal);
    free(j->joints_lengths);
    free(j->joints_min_angles);
    free(j->joints_max_angles);

    j->joints_positions = NULL;
    j->joints_goal = NULL;
    j->joints_min_angles = NULL;
    j->joints_max_angles = NULL;
    j->joints_lengths = NULL;
    j->joint_count = 0;
}

void JointsFReach(Joints *j, const Vector2 target) {
    const int joint_count = j->joint_count;
    Vector2 *joints_position = j->joints_positions;
    const float *joints_lengths = j->joints_lengths;

    //joints_position[joint_count - 1] = target;
    joints_position[joint_count - 1] = target;

    for (int i = joint_count - 2; i >= 0; --i) {
        Vector2 arm_to_tail_vector_normalized =
                Vector2Normalize(Vector2Subtract(joints_position[i], joints_position[i + 1]));


        joints_position[i] = Vector2Add(joints_position[i + 1],
                                        Vector2Scale(arm_to_tail_vector_normalized, joints_lengths[i]));
    }
};

void JointsBReach(Joints *j) {
    const int joint_count = j->joint_count;
    Vector2 *joints_position = j->joints_positions;
    const float *joints_lengths = j->joints_lengths;

    joints_position[0] = j->joints_start_position;

    Vector2 historical_direction = {0.f, -1.f};

    for (int i = 1; i < joint_count; ++i) {
         Vector2 tail_to_arm_vector_normalized =
                Vector2Normalize(Vector2Subtract(joints_position[i], joints_position[i - 1]));

        if (i != 1) historical_direction = Vector2Normalize(Vector2Subtract(joints_position[i - 1], joints_position[i - 2]));
        float angle = Vector2Angle(historical_direction, tail_to_arm_vector_normalized);

        if (angle > j->joints_max_angles[i]) {
            tail_to_arm_vector_normalized = Vector2Rotate(historical_direction, j->joints_max_angles[i]);
        }
        if (angle < j->joints_min_angles[i]) {
            tail_to_arm_vector_normalized = Vector2Rotate(historical_direction, j->joints_min_angles[i]);
        }


        joints_position[i] = Vector2Add(joints_position[i - 1],
                                        Vector2Scale(tail_to_arm_vector_normalized, joints_lengths[i - 1]));
    }
};

void JointsMakeVelocity(Joints *j) {
    Vector2 A;
    Vector2 B;
    float speed = 500.0f;  // px/s
    float dt = GetFrameTime();

    for (int i = 0; i < j->joint_count; ++i) {
        A = j->joints_positions[i];
        B = j->joints_goal[i];

        Vector2 delta = Vector2Subtract(B, A);
        float dist = Vector2Length(delta);

        if (dist > 0.001f)
        {
            Vector2 dir = Vector2Scale(delta, 1.0f / dist);
            float step = speed * dt;

            if (step > dist)
                step = dist;

            j->joints_positions[i] = Vector2Add(j->joints_positions[i], Vector2Scale(dir, step));
        }
    }
}

void JointsFABRIK(Joints *j, const Vector2 target) {
    JointsFReach(j, target);
    JointsBReach(j);
    JointsMakeVelocity(j);
}

//
//
// static Vector2 clamp_angle_normalized(Vector2 v1, Vector2 v2, float min_angle, float max_angle) {
//     float angle = Vector2Angle(v1, v2);
//     if (angle < min_angle) return Vector2Rotate(v1, -max_angle);
//     if (angle > max_angle) return Vector2Rotate(v1, max_angle);
//
//     return v2;
// }
//
// void JointChain::FReach() {
//     const int n = (int) joints.size();
//
//     joints[n - 1].pos = end_pos;
//
//     for (int i = n - 2; i >= 0; i--) {
//         Vector2 direction = Vector2Subtract(joints[i].pos, joints[i + 1].pos);
//         Vector2 direction_norm = Vector2Normalize(direction);
//
//         // if (n != 0) {
//         //     direction_norm = clamp_angle_normalized(
//         //         joints[i - 1].direction,
//         //         Vector2Negate(direction_norm),
//         //         joints[i].min_angle,
//         //         joints[i].max_angle
//         //     );
//         // }else {
//         //     direction_norm = clamp_angle_normalized(
//         //         {0,-1},
//         //         Vector2Negate(direction_norm),
//         //         joints[i].min_angle,
//         //         joints[i].max_angle
//         //     );
//         // }
//
//         direction_norm = Vector2Negate(direction_norm);
//
//
//         Vector2 step = Vector2Scale(direction_norm, joints[i].length);
//         joints[i].pos = Vector2Subtract(joints[i + 1].pos, step);
//
//         joints[i].direction = direction_norm;
//     }
// }
//
// void JointChain::BReach() {
//     joints[0].pos = start_pos;
//
//     for (int i = 0; i < joints.size() - 1; i++) {
//         Vector2 direction = Vector2Subtract(joints[i + 1].pos, joints[i].pos);
//
//         Vector2 direction_norm = Vector2Normalize(direction);
//
//
//         if (i != 0) {
//             direction_norm = clamp_angle_normalized(
//                 joints[i - 1].direction,
//                 direction_norm,
//                 joints[i].min_angle,
//                 joints[i].max_angle
//             );
//         } else {
//             direction_norm = clamp_angle_normalized(
//                 {0, -1},
//                 direction_norm,
//                 joints[i].min_angle,
//                 joints[i].max_angle
//             );
//         }
//
//         direction = Vector2Scale(direction_norm, joints[i].length);
//
//         joints[i + 1].pos = Vector2Add(joints[i].pos, direction);
//         joints[i + 1].direction = direction_norm;
//     }
// }
//
//
// void JointChain::update() {
//     float distance = Vector2Distance(joints[joints.size() - 1].pos, end_pos);
//     if (distance > 0.1f) {
//         FReach();
//         BReach();
//     }
// }
//
//
// void JointChain::draw() {
//     for (int i = 0; i < joints.size() - 1; ++i) {
//         DrawLineEx(joints[i].pos, joints[i + 1].pos, JOINT_WIDTH,BLACK);
//     }
//
//     for (int i = 0; i < joints.size(); ++i) {
//         DrawCircleV(joints[i].pos,JOINT_RADIUS, JOINT_COLOR);
//         DrawCircleV(joints[i].pos,JOINT_RADIUS * 0.6, RAYWHITE);
//     }
//
//     for (int i = 0; i < joints.size() - 1; ++i) {
//         Vector2 dir = Vector2Normalize(joints[i - 1].direction);
//         dir.x *= JOINT_RADIUS;
//         dir.y *= JOINT_RADIUS;
//
//
//         Vector2 max_angle_v = {
//             dir.x * cosf(joints[i].max_angle) - dir.y * sinf(joints[i].max_angle),
//             dir.x * sinf(joints[i].max_angle) + dir.y * cosf(joints[i].max_angle)
//         };
//
//
//         Vector2 min_angle_v = {
//             dir.x * cosf(joints[i].min_angle) - dir.y * sinf(joints[i].min_angle),
//             dir.x * sinf(joints[i].min_angle) + dir.y * cosf(joints[i].min_angle)
//         };
//
//
//         DrawLineEx(joints[i].pos, Vector2Add(joints[i].pos, max_angle_v), 2.f, GREEN);
//         DrawLineEx(joints[i].pos, Vector2Add(joints[i].pos, min_angle_v), 2.f, GREEN);
//     }
//
//
//     DrawCircleLinesV(end_pos,JOINT_RADIUS, RED);
// }
