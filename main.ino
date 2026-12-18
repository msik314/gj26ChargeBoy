#include <Arduboy2.h>
#include <ArduboyFX.h>
#include "globals.h"
#include "fxmath.h"
#include "entity.h"
#include "character.h"
#include "camera.h"
#include "level.h"

Arduboy2 gAb;
Character player;
Camera gCam;
Level level;

void setup() {
  gAb.begin();
  gAb.setFrameRate(60);
  initCharacter(&player);
  gCam = (Camera) { CAMERA_HALF_WIDTH_FX, CAMERA_HEIGHT_FX + CAMERA_HALF_HEIGHT_FX };
  entityAlive = 0;
  level.data = tileData;
  level.numColumns = 32;
}

void loop() {
  if (!gAb.nextFrame()) return;
  gAb.setCursor(0, 0);
  gAb.pollButtons();

  updateCharacter(&player);

  updateCamera(&gCam, &player);
  
  drawLevel(&level);
  drawCharacter(&player);

  FX::display(CLEAR_BUFFER);
}
