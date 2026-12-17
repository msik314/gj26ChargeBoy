#include "globals.h"
#include "camera.h"

#include "fxmath.h"

void updateCamera(Vec2* c, const Entity* target)
{
  Vec2 lookPos = target->pos;

  bool restrict_h = abs(target->vel.x) >= FXHALF;
  lookPos.x += restrict_h ? mul(CAMERA_HALF_WIDTH_FX, sign(target->vel.x)) : FX0;

  bool restrict_v = abs(target->vel.y) >= FXHALF;
  lookPos.y += restrict_v ? mul(CAMERA_HALF_HEIGHT_FX, sign(target->vel.y)) : FX0;

  Fx16 dx = lookPos.x - c->x; 
  if (abs(dx) >= (restrict_h ? mul(FXHALF, CAMERA_HALF_WIDTH_FX) : CAMERA_HALF_WIDTH_FX - fx(8)))
  {
    c->x += mul(sign(dx), CAMERA_SPEED_H);
  }
  else
  {
    c->x += clamp(target->vel.x, -CAMERA_SPEED_H, CAMERA_SPEED_H);
  }

  Fx16 dy = lookPos.y - c->y; 
  if (abs(dy) >= (restrict_v ? mul(FXHALF, CAMERA_HALF_HEIGHT_FX) : CAMERA_HALF_HEIGHT_FX - fx(8)))
  {
    c->y += mul(sign(dy), CAMERA_SPEED_H);
  }
  else
  {
    c->y += clamp(target->vel.y, -CAMERA_SPEED_V, CAMERA_SPEED_V);
  }
}