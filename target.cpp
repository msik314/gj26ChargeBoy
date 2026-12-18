#include "target.h"
#include "globals.h"
#include <Arduboy2.h>

void createTarget(Vec2 pos)
{
  Target* t = (Target*)entityAlloc();
  if (!t) return;
  
  *t = (Target){ };
  t->type = TYPE_TARGET;
  t->pos = pos;
}

void initTarget(Target* t)
{
  t->initialized = true;
}

void updateTarget(Target* t)
{
  if (t->stunned)
  {
    entityKill((Entity*)t);
  }
}

void drawTarget(Target* t)
{
  int16_t x = i(t->pos.x - gCam.x + CAMERA_HALF_WIDTH_FX);
  int16_t y = i(t->pos.y - gCam.y + CAMERA_HALF_HEIGHT_FX);
  gAb.fillCircle(x, y, i(TARGET_INNER), WHITE);
  gAb.drawCircle(x, y, i(TARGET_RADIUS), WHITE);
}

bool targetTest(Target* t, Vec2 point)
{
  Vec2 delta = point - t->pos;
  bool hit = abs(delta.x) <= TARGET_RADIUS && abs(delta.y) <= TARGET_RADIUS;
  t->stunned |= hit;
  return hit;
}

bool targetTest(Target* t, Vec2 point, Vec2 size)
{
  Vec2 delta = point - t->pos;
  bool hit = abs(delta.x) <= TARGET_RADIUS + size.x && abs(delta.y) <= TARGET_RADIUS + size.y;
  t->stunned |= hit;
  return hit;
}