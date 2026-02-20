#include "joint3D.h"

#include <ranges>

#include "raymath.h"

static Vector3 ConstrainDirToCone(Vector3 dir, Vector3 axis, float maxAngleRad) {
    dir = Vector3Normalize(dir);
    axis = Vector3Normalize(axis);

    float cosMax = cosf(maxAngleRad);

    float d = Vector3DotProduct(axis, dir);

    // jest w stożku -> zostaw
    if (d >= cosMax) return dir;

    // przypadek prawie "dokładnie przeciwnie" (brak stabilnej składowej bocznej)
    // wybieramy dowolny prostopadły
    Vector3 lateral = Vector3Subtract(dir, Vector3Scale(axis, d));
    float lateralLen = Vector3Length(lateral);
    if (lateralLen < 1e-6f) {
        // axis prawie równoległy do (0,1,0)? dobierz inną bazę
        Vector3 any = (fabsf(axis.y) < 0.99f) ? Vector3{0, 1, 0} : Vector3{1, 0, 0};
        lateral = Vector3CrossProduct(axis, any);
        lateral = Vector3Normalize(lateral);
    } else {
        lateral = Vector3Scale(lateral, 1.0f / lateralLen); // normalize
    }

    // kierunek na powierzchni stożka
    float sinMax = sinf(maxAngleRad);
    Vector3 constrained =
            Vector3Add(Vector3Scale(axis, cosMax),
                       Vector3Scale(lateral, sinMax));

    return Vector3Normalize(constrained);
}

void Joint::draw() const {
    DrawSphereWires(position, radius, 16, 16, WHITE);


    Vector3 axis = cone_axis_world;
    float axisLen = Vector3Length(axis);
    if (axisLen < 1e-6f) axis = (Vector3){0, 1, 0};
    axis = Vector3Normalize(axis);


    float h = (arm_length > 1e-3f) ? arm_length : 2.0f;

    float r = tanf(cone_max) * h;


    Vector3 ref = (fabsf(axis.y) < 0.99f) ? (Vector3){0, 1, 0} : (Vector3){1, 0, 0};
    Vector3 u = Vector3Normalize(Vector3CrossProduct(axis, ref));
    Vector3 v = Vector3CrossProduct(axis, u);


    Vector3 apex = position;
    Vector3 baseCenter = Vector3Add(apex, Vector3Scale(axis, h));

    const int seg = 24;
    Vector3 prev = {0};

    for (int i = 0; i <= seg; i++) {
        float t = (float) i / (float) seg;
        float ang = t * 2.0f * PI;

        Vector3 circleDir = Vector3Add(Vector3Scale(u, cosf(ang)), Vector3Scale(v, sinf(ang)));
        Vector3 pt = Vector3Add(baseCenter, Vector3Scale(circleDir, r));

        if (i < seg) DrawLine3D(apex, pt, ORANGE);

        if (i > 0) DrawLine3D(prev, pt, ORANGE);

        prev = pt;
    }

    DrawLine3D(apex, baseCenter, ORANGE);
}

void JointChain::init() {
    for (int i = 1; i < joints.size(); i++) {
        joints[i].position.y = joints[i - 1].arm_length + joints[i - 1].position.y;
    }
}

void JointChain::FReach(const Vector3 end_pos) {
    const int number_of_joints = static_cast<int>(joints.size());

    joints[number_of_joints - 1].position = end_pos;

    for (int i = number_of_joints - 2; i >= 0; i--) {
        Vector3 direction = Vector3Subtract(joints[i].position, joints[i + 1].position);
        Vector3 direction_norm = Vector3Normalize(direction);


        direction_norm = ConstrainDirToCone(
            direction_norm,
            joints[i].cone_axis_world,
            joints[i].cone_max
        );


        direction = Vector3Scale(direction_norm, joints[i].arm_length);

        joints[i].position = Vector3Add(joints[i + 1].position, direction);

        joints[i].direction = Vector3Scale(direction_norm, -1.0f);
    }
}

void JointChain::BReach() {
    joints[0].position = starting_position;

    for (int i = 0; i < joints.size() - 1; i++) {
        Vector3 direction = Vector3Subtract(joints[i + 1].position, joints[i].position);
        Vector3 direction_norm = Vector3Normalize(direction);

        direction_norm = ConstrainDirToCone(
            direction_norm,
            joints[i].cone_axis_world,
            joints[i].cone_max
        );

        direction = Vector3Scale(direction_norm, joints[i].arm_length);

        joints[i + 1].position = Vector3Add(joints[i].position, direction);

        joints[i + 1].direction = direction_norm;
        joints[i + 1].cone_axis_world = joints[i + 1].direction;
    }
}

void JointChain::update(const Vector3 end_pos) {
    const float distance = Vector3Distance(joints[joints.size() - 1].position, end_pos);
    if (distance > 0.1f) {
        FReach(end_pos);
        BReach();
    }
}


void JointChain::draw() const {
    for (const Joint &joint: joints) {
        joint.draw();
    }
}
