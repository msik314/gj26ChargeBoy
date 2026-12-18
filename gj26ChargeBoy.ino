#include <Arduboy2.h>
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
bool resetFlag;


void loadSprites()
{
  uint16_t numSprites = pgm_read_word(&spriteCount);
  const uint8_t* cursor = spriteData;
  const uint8_t end = cursor + 5 * numSprites;
  while(cursor < end)
  {
    uint8_t tf = pgm_read_byte(cursor++);
    uint8_t xLow = pgm_read_byte(cursor++);
    uint8_t xHigh = pgm_read_byte(cursor++);
    uint8_t yLow = pgm_read_byte(cursor++);
    uint8_t yHigh = pgm_read_byte(cursor++);

    if ((tf & 0x0f) == TYPE_TARGET)
    {
      Fx16 x = (Fx16)(xLow) | ((Fx16)xHigh << 8);
      Fx16 y = (Fx16)(yLow) | ((Fx16)yHigh << 8);
      createTarget((Vec2){ x, y });
    }
  }
}

void reset()
{
  Fx16 chx = pgm_read_word(&playerSpawn.x);
  Fx16 chy = pgm_read_word(&playerSpawn.y);
  initCharacter(&player, (Vec2){ chx, chy });

  Fx16 cmx = pgm_read_word(&cameraSpawn.x);
  Fx16 cmy = pgm_read_word(&cameraSpawn.y);
  gCam = (Camera) { cmx, cmy };
  entityAlive = 0;
  loadSprites();
  resetFlag = false;
}

void setup()
{
  gAb.begin();
  gAb.setFrameRate(60);
  gLevel.data = tileData;
  gLevel.numColumns = pgm_read_word(&tileColumnCount);
  gLevel.firstColumn = 0;

  reset();
}

void loop()
{
  if (!gAb.nextFrame()) return;
  gAb.setCursor(0, 0);
  gAb.pollButtons();
  if(resetFlag) reset();

  updateCharacter(&player);

  updateCamera(&gCam, &player);
  uint16_t e = entityAlive;
  for (int16_t i = 0; e; ++i)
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

  gAb.display(CLEAR_BUFFER);
}
