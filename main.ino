#include <Arduboy2.h>
#include <ArduboyFX.h>
#include "globals.h"
#include "fxmath.h"
#include "entity.h"
#include "character.h"
#include "camera.h"
#include "bgSprites.h"
#include "level.h"

Arduboy2 gAb;
Character player;
Camera gCam;

void setup() {
  gAb.begin();
  gAb.setFrameRate(60);
  initCharacter(&player);
  gCam = (Camera) { CAMERA_HALF_WIDTH_FX, CAMERA_HEIGHT_FX + CAMERA_HALF_HEIGHT_FX };
  entityAlive = 0;
}

void loop() {
  if (!gAb.nextFrame()) return;
  gAb.setCursor(0, 0);
  gAb.pollButtons();
  
  updateCharacter(&player);

  updateCamera(&gCam, &player);
  
  drawCharacter(&player);
  
  int16_t x = i(gCam.x);
  int16_t end = x + CAMERA_WIDTH_I;

  x = (x & ~(0x7)) - x;
  int16_t y = 2 * CAMERA_HEIGHT_I - 16 - i(gCam.y) + CAMERA_HALF_HEIGHT_I;
  if (y < CAMERA_HEIGHT_I)
  {
    while (x < end)
    {
      gAb.drawBitmap(x, y, sprBlock, 8, 8, WHITE);
      x += 8;
    }
  }

  FX::display(CLEAR_BUFFER);
}
