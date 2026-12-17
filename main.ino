#include <Arduboy2.h>
#include "globals.h"
#include "fxmath.h"
#include "entity.h"
#include "character.h"
#include "camera.h"

Arduboy2 gAb;
Character player;
Camera gCam;

void setup() {
  gAb.begin();
  gAb.setFrameRate(60);
  initCharacter(&player);
  gCam = (Camera) { CAMERA_HALF_WIDTH_FX, fx(128) + CAMERA_HALF_HEIGHT_FX };
}


void loop() {
  if (!gAb.nextFrame()) return;
  gAb.setCursor(0, 0);
  gAb.pollButtons();
  
  updateCharacter(&player);

  updateCamera(&gCam, &player);
  
  drawCharacter(&player);
  gAb.drawFastHLine(0, 240 - i(gCam.y) + CAMERA_HALF_HEIGHT_I, 128, WHITE);
  gAb.display(CLEAR_BUFFER);
}
