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
Level gLevel;

void setup() {
  gAb.begin();
  gAb.setFrameRate(60);
  initCharacter(&player);
  gCam = (Camera) { CAMERA_HALF_WIDTH_FX, CAMERA_HEIGHT_FX + CAMERA_HALF_HEIGHT_FX };
  entityAlive = 0;
  gLevel.data = tileData;
  gLevel.numColumns = 32;
  gLevel.firstColumn = 0;
}

void loop() {
  if (!gAb.nextFrame()) return;
  gAb.setCursor(0, 0);
  gAb.pollButtons();

  updateCharacter(&player);

  updateCamera(&gCam, &player);
  
  drawLevel(&gLevel);
  drawCharacter(&player);

  FX::display(CLEAR_BUFFER);
}
