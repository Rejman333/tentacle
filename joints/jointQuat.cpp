#import "jointQuat.h"

#include <cstdio>

void joint_update(Joint &joint, float dt) {
    float speedDeg = 120.0f;
    joint.yawY += DEG2RAD * speedDeg * dt;

    Quaternion q = QuaternionFromAxisAngle({0, 1, 0}, joint.yawY);
    q = QuaternionNormalize(q);

    joint.quaternion = {q.x, q.y, q.z, q.w};
}

void joint_draw(const Joint &joint, float radius, Color color) {
    // kula w centrum jointa
    DrawSphereWires(joint.pos, radius, 16, 16, color);

    Quaternion q = joint.quaternion;


    Vector3 ox = {radius, 0, 0};
    Vector3 oy = {0, radius, 0};
    Vector3 oz = {0, 0, radius};


    Vector3 rx = Vector3RotateByQuaternion(ox, q);
    Vector3 ry = Vector3RotateByQuaternion(oy, q);
    Vector3 rz = Vector3RotateByQuaternion(oz, q);

    printf("==================\n");
    printf("rx: (%f, %f, %f)\n", rx.x, rx.y, rx.z);
    printf("ry: (%f, %f, %f)\n", ry.x, ry.y, ry.z);
    printf("rz: (%f, %f, %f)\n", rz.x, rz.y, rz.z);
    printf("==================\n");


    DrawSphere(Vector3Add(joint.pos, rx), 0.1f, RED);
    DrawSphere(Vector3Add(joint.pos, ry), 0.1f, GREEN);
    DrawSphere(Vector3Add(joint.pos, rz), 0.1f, BLUE);
}

void joint_draw_rotation_axis(const Joint &joint, float axisLen) {
    Quaternion q = {joint.quaternion.x, joint.quaternion.y, joint.quaternion.z, joint.quaternion.w};

    // zabezpieczenie: jeśli quaternion zerowy, traktuj jako identity
    if (q.x == 0 && q.y == 0 && q.z == 0 && q.w == 0) q = QuaternionIdentity();

    q = QuaternionNormalize(q);

    Vector3 axis = {0, 1, 0};
    float angle = 0.0f;

    QuaternionToAxisAngle(q, &axis, &angle);

    // gdy brak obrotu (albo bardzo mały), oś jest praktycznie losowa
    if (fabsf(angle) < 1e-4f) {
        // pokaż np. domyślną oś (żeby nie "migało")
        axis = (Vector3){0, 1, 0};
        angle = 0.0f;
    } else {
        axis = Vector3Normalize(axis);
    }

    // rysuj oś jako linię przechodzącą przez joint w obie strony
    Vector3 a = Vector3Add(joint.pos, Vector3Scale(axis, -axisLen));
    Vector3 b = Vector3Add(joint.pos, Vector3Scale(axis, axisLen));

    DrawLine3D(a, b, WHITE);

    DrawCylinderEx(
        a,
        b,
        0.05f,
        0.05f,
        16,
        WHITE
    );
}
