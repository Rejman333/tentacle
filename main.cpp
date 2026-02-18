#include "joints/joint3D.h"
#include <cmath>
#include <cstdio>

#include "raymath.h"

constexpr int WORLD_W = 2560;
constexpr int WORLD_H = 1440;

constexpr int UI_W = 1920;
constexpr int UI_H = 1080;

constexpr int WINDOW_W = 1920;
constexpr int WINDOW_H = 1080;

constexpr float UI_SCALE_BOOST = 1.20f;

inline float Minf(float a, float b) { return (a < b) ? a : b; }

void draw_word() {
    DrawGrid(20, 2.0f);
    float thickness = 0.015f;
    float length = 20.0f;
    DrawCylinderEx(
        {-length, 0, 0}, {length, 0, 0},
        thickness, thickness,
        12, RED
    );

    DrawCylinderEx(
        {0, -length, 0}, {0, length, 0},
        thickness, thickness,
        12, GREEN
    );

    DrawCylinderEx(
        {0, 0, -length}, {0, 0, length},
        thickness, thickness,
        12, BLUE
    );
}


void UpdateTentacleSnake(Model &model, ModelAnimation &poseAnim) {
    for (int i = 0; i < poseAnim.boneCount; i++)
        poseAnim.framePoses[0][i] = model.bindPose[i];

    const int startBone = 10;


    float ax = DEG2RAD * 10;
    float az = DEG2RAD * 10;

    Transform tr = poseAnim.framePoses[0][startBone];

    Quaternion qx = QuaternionFromAxisAngle((Vector3){1, 0, 0}, ax);
    Quaternion qz = QuaternionFromAxisAngle((Vector3){0, 0, 1}, az);
    //
    // Quaternion delta = QuaternionMultiply(qz, qx);
    //delta = QuaternionNormalize(delta);


    tr.rotation = QuaternionMultiply(qx, tr.rotation);
    tr.rotation = QuaternionNormalize(tr.rotation);
    poseAnim.framePoses[0][startBone] = tr;


    UpdateModelAnimation(model, poseAnim, 0);
}


int main() {
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(WINDOW_W, WINDOW_H, "Tentacles Demo");
    SetTargetFPS(60);
    DisableCursor();

    Camera3D camera = {0};
    camera.position = {10.0f, 10.0f, 10.0f};
    camera.target = {0.0f, 0.0f, 0.0f};
    camera.up = {0.0f, 1.0f, 0.0f};
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    RenderTexture2D worldRT = LoadRenderTexture(WORLD_W, WORLD_H);
    RenderTexture2D uiRT = LoadRenderTexture(UI_W, UI_H);

    SetTextureFilter(worldRT.texture, TEXTURE_FILTER_BILINEAR);
    SetTextureFilter(uiRT.texture, TEXTURE_FILTER_BILINEAR);


    const float sw = (float) GetScreenWidth();
    const float sh = (float) GetScreenHeight();

    const float worldScale = Minf(sw / (float) WORLD_W, sh / (float) WORLD_H);
    const float worldDestW = (float) WORLD_W * worldScale;
    const float worldDestH = (float) WORLD_H * worldScale;
    const float worldOffX = (sw - worldDestW) * 0.5f;
    const float worldOffY = (sh - worldDestH) * 0.5f;

    const float uiScaleToWorld = (worldDestW / (float) UI_W) * UI_SCALE_BOOST;

    const float uiDestW = (float) UI_W * uiScaleToWorld;
    const float uiDestH = (float) UI_H * uiScaleToWorld;

    const float uiOffX = worldOffX;
    const float uiOffY = worldOffY;

    Model model = LoadModel("../arm/source/robotic_tentacle.glb");
    printf("boneCount = %d\n", model.boneCount);
    for (int i = 0; i < model.boneCount; i++) {
        printf("[%d] name=%s parent=%d\n", i, model.bones[i].name, model.bones[i].parent);
    }

    // Tworzymy własną "animację" 1-klatkową jako bufor pozy
    ModelAnimation poseAnim = {0};
    poseAnim.boneCount = model.boneCount;
    poseAnim.frameCount = 1;
    poseAnim.bones = model.bones; // wystarczy wskazać na te same BoneInfo

    poseAnim.framePoses = (Transform **) MemAlloc(sizeof(Transform *) * poseAnim.frameCount);
    poseAnim.framePoses[0] = (Transform *) MemAlloc(sizeof(Transform) * poseAnim.boneCount);

    // Start: bind pose
    for (int i = 0; i < poseAnim.boneCount; i++)
        poseAnim.framePoses[0][i] = model.bindPose[i];


    Joint joint;

    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_F11)) ToggleFullscreen();
        if (IsKeyPressed(KEY_Z)) camera.target = {0.0f, 0.0f, 0.0f};

        float dt = GetFrameTime();
        UpdateTentacleSnake(model, poseAnim);


        UpdateModelAnimation(model, poseAnim, 0);


        UpdateCamera(&camera, CAMERA_FREE);

        // ====== RENDER ŚWIATA ======
        BeginTextureMode(worldRT);
        ClearBackground(BLACK);
        BeginMode3D(camera);
        draw_word();
        //joint.draw();
        DrawModel(model, {0, 0, 0}, 5.0f, WHITE);

        EndMode3D();
        EndTextureMode();

        BeginTextureMode(uiRT);
        ClearBackground((Color){0, 0, 0, 0}); // przezroczyste

        const int uiFontSmall = 20;
        const int uiFontTitle = 22;
        const int uiFontBig = 72;

        DrawRectangle(10, 10, 520, 130, Fade(SKYBLUE, 0.55f));
        DrawRectangleLines(10, 10, 520, 130, BLUE);

        DrawText("Free camera default controls:", 20, 20, uiFontTitle, WHITE);
        DrawText("- Mouse Wheel to Zoom in-out", 30, 50, uiFontSmall, RAYWHITE);
        DrawText("- Mouse Wheel Pressed to Pan", 30, 75, uiFontSmall, RAYWHITE);
        DrawText("- Z to zoom to (0, 0, 0)", 30, 100, uiFontSmall, RAYWHITE);

        DrawFPS(UI_W - 400, 10);
        EndTextureMode();

        // ====== SKŁADANIE ======
        BeginDrawing();
        ClearBackground(BLACK);

        DrawTexturePro(
            worldRT.texture,
            {0, 0, (float) WORLD_W, -(float) WORLD_H},
            {worldOffX, worldOffY, worldDestW, worldDestH},
            {0, 0}, 0.0f, WHITE
        );

        DrawTexturePro(
            uiRT.texture,
            {0, 0, (float) UI_W, -(float) UI_H},
            {uiOffX, uiOffY, uiDestW, uiDestH},
            {0, 0}, 0.0f, WHITE
        );
        EndDrawing();
    }

    UnloadRenderTexture(uiRT);
    UnloadRenderTexture(worldRT);

    MemFree(poseAnim.framePoses[0]);
    MemFree(poseAnim.framePoses);
    CloseWindow();
    return 0;
}
