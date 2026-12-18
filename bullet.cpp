#include "bullet.h"
#include "globals.h"
#include <Arduboy2.h>

#include "target.h"

void createBullet(Vec2 pos, bool faceLeft)
{
  Bullet* b = (Bullet*)entityAlloc();
  if (!b) return;
  
  *b = (Bullet){ };
  b->type = TYPE_BULLET;
  b->pos = pos;
  b->facing = faceLeft;
}

void initBullet(Bullet* b)
{
  b->initialized = true;
}

void updateBullet(Bullet* b)
{
  bool cleanup = !cameraIsInView(&gCam, b->pos);
  if (!cleanup)
  {
    Tile t = levelGetTile(&gLevel, b->pos);
    cleanup = (t == GEO_BLOCK) || (t == GEO_SPIKE);
  }

  if (cleanup)
  {
    entityKill((Entity*)b);
    return;
  }

  uint16_t e = entityAlive;
  for (int16_t i = 0; e; ++i)
  {
    if (e & 1)
    {
      Entity* ent = (Entity*)&entityPool[i];
      if (ent->type == TYPE_TARGET)
      {
        targetTest((Target*)ent, b->pos);
      }
    }
    e >>= 1;
  }

  b->pos.x += b->facing ? -BULLET_SPEED : BULLET_SPEED;
}

void drawBullet(Bullet* b)
{
  int16_t x = i(b->pos.x - gCam.x + CAMERA_HALF_WIDTH_FX);
  int16_t y = i(b->pos.y - gCam.y + CAMERA_HALF_HEIGHT_FX);
  gAb.fillCircle(x, y, i(BULLET_RADIUS), WHITE);
}