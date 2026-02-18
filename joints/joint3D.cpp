#include "joint3D.h"
#include "raymath.h"


void Joint::draw() const
{
    DrawSphereWires(p, radius, 16, 16, WHITE);

    // --- 2) STOŻEK OGRANICZEŃ ---
    Vector3 axis = coneAxisWorld;
    float axisLen = Vector3Length(axis);
    if (axisLen < 1e-6f) axis = (Vector3){0, 1, 0};
    axis = Vector3Normalize(axis);

    // długość stożka (jak daleko ma sięgać)
    float h = (len > 1e-3f) ? len : 2.0f;

    // promień podstawy stożka
    float r = tanf(coneMax) * h;

    // wyznacz bazę prostopadłą do osi: u,v
    Vector3 ref = (fabsf(axis.y) < 0.99f) ? (Vector3){0, 1, 0} : (Vector3){1, 0, 0};
    Vector3 u = Vector3Normalize(Vector3CrossProduct(axis, ref));
    Vector3 v = Vector3CrossProduct(axis, u); // już prostopadłe i jednostkowe

    // apex stożka to joint (p)
    Vector3 apex = p;
    // środek podstawy stożka
    Vector3 baseCenter = Vector3Add(apex, Vector3Scale(axis, h));

    const int seg = 24;
    Vector3 prev = {0};

    for (int i = 0; i <= seg; i++)
    {
        float t = (float)i / (float)seg;
        float ang = t * 2.0f * PI;

        Vector3 circleDir = Vector3Add(Vector3Scale(u, cosf(ang)), Vector3Scale(v, sinf(ang)));
        Vector3 pt = Vector3Add(baseCenter, Vector3Scale(circleDir, r));

        // krawędź stożka: apex -> punkt na okręgu
        if (i < seg) DrawLine3D(apex, pt, ORANGE);

        // okrąg podstawy
        if (i > 0) DrawLine3D(prev, pt, ORANGE);

        prev = pt;
    }

    // (opcjonalnie) oś stożka dla debug
    DrawLine3D(apex, baseCenter, ORANGE);
}


// void JointChain::FReach() {
//     const size_t n = joints.size();
//
//     joints[n - 1].pos = end_pos;
//
//     for (int i = n - 2; i >= 0; i--) {
//
//         Vector3 direction = Vector3Subtract(joints[i].pos, joints[i + 1].pos);
//         Vector3 direction_norm = Vector3Normalize(direction);
//
//         direction = Vector3Scale(direction_norm, joints[i].length);
//
//         joints[i].pos = Vector3Add(joints[i + 1].pos, direction);
//
//         joints[i].direction = Vector3Scale(direction_norm, -1.0f);
//     }
// }
//
// void JointChain::BReach() {
//     joints[0].pos = start_pos;
//
//     for (int i = 0; i < joints.size() - 1; i++) {
//
//         Vector3 direction = Vector3Subtract(joints[i + 1].pos, joints[i].pos);
//         Vector3 direction_norm = Vector3Normalize(direction);
//
//         direction = Vector3Scale(direction_norm, joints[i].length);
//
//         joints[i + 1].pos = Vector3Add(joints[i].pos, direction);
//
//         joints[i + 1].direction = direction_norm;
//     }
// }
//
// void JointChain::update() {
//     float distance = Vector3Distance(joints[joints.size() - 1].pos, end_pos);
//     if (distance > 0.1f) {
//         FReach();
//         BReach();
//     }
// }
//
// void JointChain::draw() {
//     for (int i = 0; i < joints.size() - 1; ++i) {
//         //DrawLine3D(joints[i].pos, joints[i+1].pos,joints[i].width,BLACK);
//         //DrawLine3D(joints[i].pos, joints[i + 1].pos,BLACK);
//         //DrawCubeBetweenPoints(joints[i].pos, joints[i + 1].pos, 0.1f, BLACK);
//
//         DrawCylinderEx(joints[i].pos, joints[i + 1].pos,0.6,0.6,4,BLUE);
//         DrawCylinderWiresEx(joints[i].pos, joints[i + 1].pos,0.6,0.6,4,DARKBLUE);
//     }
//
//     for (int i = 0; i < joints.size(); ++i) {
//         DrawSphere(joints[i].pos,JOINT_RADIUS,JOINT_COLOR);
//     }
//
//     DrawCircle3D(end_pos,JOINT_RADIUS,{0,0,0},0, RED);
//     //DrawSphere(end_pos,JOINT_RADIUS, RED);
//
// }

