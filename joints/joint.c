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
        //DrawCircleV(j->joints_positions[i], j->joints_lengths[i] * 0.6f, RAYWHITE);
    }

    for (int i = 0; i < j->joint_count; ++i) {

        Vector2 joint_orientation = {0, -j->joints_lengths[0]};
        if (i != 0) joint_orientation =  Vector2Subtract(j->joints_positions[i], j->joints_positions[i-1]);

        const Vector2 min_target = Vector2Rotate(joint_orientation, j->joints_min_angles[i]);
        const Vector2 max_target = Vector2Rotate(joint_orientation, j->joints_max_angles[i]);

        DrawLineEx(j->joints_positions[i], Vector2Add(min_target, j->joints_positions[i]), 3,DARKGREEN);
        DrawLineEx(j->joints_positions[i], Vector2Add(max_target, j->joints_positions[i]), 3,DARKGREEN);
    }

    // for (int i = 0; i < j->joint_count; ++i) {
    //     DrawCircleLinesV(j->joints_goal[i], 20,ORANGE);
    // }
}

void ApplyBreathingStretch(Joints* j)
{
    float time = GetFrameTime();
    Vector2* joints = j->joints_positions;
    int joint_count = j->joint_count;

    float amplitude = 3.0f;
    float frequency = 2.0f;

    for (int i = 1; i < joint_count; ++i)
    {
        Vector2 dir = Vector2Normalize(
            Vector2Subtract(joints[i], joints[i - 1])
        );

        // wektor prostopadły
        Vector2 normal = { -dir.y, dir.x };

        float phase = time * frequency + i * 0.5f;
        float offset = sinf(phase) * amplitude;

        joints[i] = Vector2Add(joints[i],
            Vector2Scale(normal, offset)
        );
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
    const int joint_count = j->joint_count;
    Vector2 *joints_position = j->joints_positions;
    Vector2 *joints_goal = j->joints_goal;
    const float *joints_lengths = j->joints_lengths;

    for (int i = 1; i < joint_count; ++i) {
        float deltaTime = GetFrameTime();
        Vector2 from_parent_to_childe_norm = Vector2Normalize(Vector2Subtract(joints_position[i], joints_position[i-1]));
        Vector2 from_parent_to_childe_goal_norm = Vector2Normalize(Vector2Subtract(joints_goal[i], joints_position[i-1]));
        float angle = Vector2Angle(from_parent_to_childe_norm, from_parent_to_childe_goal_norm);
        float max_rotation_speed = 10.0f;
        float rotation_step = max_rotation_speed * deltaTime;
        float rotation = Clamp(Clamp(angle, -rotation_step, rotation_step), j->joints_min_angles[i], j->joints_max_angles[i] );

        from_parent_to_childe_norm = Vector2Rotate(from_parent_to_childe_norm, rotation);
        from_parent_to_childe_norm = Vector2Scale(from_parent_to_childe_norm, joints_lengths[i-1]);

        joints_position[i] = Vector2Add(joints_position[i-1], from_parent_to_childe_norm);
    }
}

void JointsFABRIK(Joints *j, const Vector2 target) {
    JointsFReach(j, target);
    JointsBReach(j);
    //JointsMakeVelocity(j);
    //ApplyBreathingStretch(j);
}