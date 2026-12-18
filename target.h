#ifndef TARGET_H
#define TARGET_H
#include "fxmath.h"
#include "entity.h"

#define TARGET_INNER (FX1)
#define TARGET_RADIUS (0x0030)

struct Target : Entity{};

void createTarget(Vec2 pos);
void initTarget(Target* t);
void updateTarget(Target* t);
void drawTarget(Target* t);

bool targetTest(Target* t, Vec2 point);
bool targetTest(Target* t, Vec2 point, Vec2 size);

#endif