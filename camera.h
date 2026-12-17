#ifndef CAMERA_H
#define CAMERA_H

#include "fxmath.h"
#include "entity.h"

#define CAMERA_WIDTH_FX (0x0800)
#define CAMERA_HALF_WIDTH_FX (0x0400)
#define CAMERA_WIDTH_I (128)
#define CAMERA_HALF_WIDTH_I (64)

#define CAMERA_HEIGHT_FX (0x0400)
#define CAMERA_HALF_HEIGHT_FX (0x0200)
#define CAMERA_HEIGHT_I (64)
#define CAMERA_HALF_HEIGHT_I (32)

#define CAMERA_SPEED_H (0x0020)
#define CAMERA_SPEED_V (0x0020)

typedef Vec2 Camera;

static inline bool cameraIsInView(const Camera* c, Vec2 p)
{
  return (p.x >= c->x - CAMERA_HALF_WIDTH_FX) && (p.x < c->x + CAMERA_HALF_WIDTH_FX) &&
    (p.y >= c->y - CAMERA_HALF_HEIGHT_FX) && (p.y < c->y + CAMERA_HALF_HEIGHT_FX);
}

void updateCamera(Camera* c, const Entity* target);

#endif