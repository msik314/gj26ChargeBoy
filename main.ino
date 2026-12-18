#include <Arduboy2.h>
#include <ArduboyFX.h>
#include "globals.h"
#include "fxmath.h"
#include "entity.h"
#include "character.h"
#include "camera.h"
#include "level.h"
#include "bullet.h"
#include "target.h"

Arduboy2 gAb;
Character player;
Camera gCam;
Level gLevel;

void reset()
{
  initCharacter(&player);
  gCam = (Camera) { CAMERA_HALF_WIDTH_FX, CAMERA_HEIGHT_FX + CAMERA_HALF_HEIGHT_FX };
  entityAlive = 0;

  createTarget((Vec2){fx(60), fx(76)});
  createTarget((Vec2){fx(60), fx(60)});
}

void setup()
{
  gAb.begin();
  gAb.setFrameRate(60);
  gLevel.data = tileData;
  gLevel.numColumns = 32;
  gLevel.firstColumn = 0;

  reset();
}

void loop()
{
  if (!gAb.nextFrame()) return;
  gAb.setCursor(0, 0);
  gAb.pollButtons();

  updateCharacter(&player);

  updateCamera(&gCam, &player);
  uint16_t e = entityAlive;
  for (int i = 0; e; ++i)
  {
    if (e & 1)
    {
      Entity* ent = (Entity*)&entityPool[i];
      switch(ent->type)
      {
      case TYPE_BULLET:
        if(!ent->initialized)
        {
          initBullet((Bullet*)ent);
        }
        updateBullet((Bullet*)ent);
        break;
      case TYPE_TARGET:
        if(!ent->initialized)
        {
          initTarget((Target*)ent);
        }
        updateTarget((Target*)ent);
        break;
      default: break;
      }
    }
    e >>= 1;
  }

  
  drawLevel(&gLevel);

  e = entityAlive;
  for (int i = 0; e; ++i)
  {
    if (e & 1)
    {
      Entity* ent = (Entity*)&entityPool[i];
      switch(ent->type)
      {
      case TYPE_BULLET: drawBullet((Bullet*)ent); break;
      case TYPE_TARGET: drawTarget((Target*)ent); break;
      default: break;
      }
    }
    e >>= 1;
  }

  drawCharacter(&player);

  FX::display(CLEAR_BUFFER);
}
