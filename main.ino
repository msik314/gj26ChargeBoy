#include <Arduboy2.h>
#include "globals.h"
#include "character.h"
#include "fxmath.h"
#include "camera.h"

Arduboy2 gAb;
Character player;
Camera gCam;

void setup() {
  gAb.begin();
  gAb.setFrameRate(60);
  initCharacter(&player);
  gCam = (Camera) { CAMERA_HALF_WIDTH_FX, CAMERA_HALF_HEIGHT_FX };
}


void loop() {
  if (!gAb.nextFrame()) return;
  gAb.setCursor(0, 0);
  gAb.pollButtons();
  
  updateCharacter(&player);

  drawCharacter(&player);
  gAb.drawFastHLine(0, 48, 128, WHITE);
  gAb.display(CLEAR_BUFFER);
}
