#include <Arduboy2.h>
#include "globals.h"
#include "character.h"
#include "fxmath.h"

Arduboy2 gAb;
Character player;

void setup() {
  gAb.begin();
  gAb.setFrameRate(60);
  initCharacter(&player);
}

void loop() {
  if (!gAb.nextFrame()) return;
  gAb.setCursor(0, 0);
  gAb.pollButtons();
  
  updateCharacter(&player);

  drawCharacter(&player);
  gAb.display(CLEAR_BUFFER);
}
