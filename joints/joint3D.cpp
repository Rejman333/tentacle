#include "joint3D.h"
#include "raymath.h"



void JointChain::FReach() {
    const size_t n = joints.size();

    joints[n - 1].pos = end_pos;

    for (int i = n - 2; i >= 0; i--) {

        Vector3 direction = Vector3Subtract(joints[i].pos, joints[i + 1].pos);
        Vector3 direction_norm = Vector3Normalize(direction);

        direction = Vector3Scale(direction_norm, joints[i].length);

        joints[i].pos = Vector3Add(joints[i + 1].pos, direction);

        joints[i].direction = Vector3Scale(direction_norm, -1.0f);
    }
}

void JointChain::BReach() {
    joints[0].pos = start_pos;

    for (int i = 0; i < joints.size() - 1; i++) {

        Vector3 direction = Vector3Subtract(joints[i + 1].pos, joints[i].pos);
        Vector3 direction_norm = Vector3Normalize(direction);

        direction = Vector3Scale(direction_norm, joints[i].length);

        joints[i + 1].pos = Vector3Add(joints[i].pos, direction);

        joints[i + 1].direction = direction_norm;
    }
}

void JointChain::update() {
    float distance = Vector3Distance(joints[joints.size() - 1].pos, end_pos);
    if (distance > 0.1f) {
        FReach();
        BReach();
    }
}

void JointChain::draw() {
    for (int i = 0; i < joints.size() - 1; ++i) {
        //DrawLine3D(joints[i].pos, joints[i+1].pos,joints[i].width,BLACK);
        //DrawLine3D(joints[i].pos, joints[i + 1].pos,BLACK);
        //DrawCubeBetweenPoints(joints[i].pos, joints[i + 1].pos, 0.1f, BLACK);

        DrawCylinderEx(joints[i].pos, joints[i + 1].pos,0.6,0.6,4,BLUE);
        DrawCylinderWiresEx(joints[i].pos, joints[i + 1].pos,0.6,0.6,4,DARKBLUE);
    }

    for (int i = 0; i < joints.size(); ++i) {
        DrawSphere(joints[i].pos,JOINT_RADIUS,JOINT_COLOR);
    }

    DrawCircle3D(end_pos,JOINT_RADIUS,{0,0,0},0, RED);
    //DrawSphere(end_pos,JOINT_RADIUS, RED);

}

