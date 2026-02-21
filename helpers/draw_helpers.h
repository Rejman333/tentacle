#pragma once
#include "raylib.h"

#define TARGET_COLOR RED
#define TARGET_RADIUS 20.

static inline void TargetDraw(const Vector2 target) {
    DrawCircleLinesV(target, TARGET_RADIUS, TARGET_COLOR);
};