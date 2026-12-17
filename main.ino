#include <Arduboy2.h>
#include "fxmath.h"
#include "character.h"

Arduboy2 arduboy;
Character player;

void setup() {
  arduboy.begin();
  arduboy.setFrameRate(60);
  player.pos = (Vec2){ fx(64), fx(32) };
  player.vel = (Vec2){ fx(), fx() };
}

void loop() {
  if (!arduboy.nextFrame()) return;
  arduboy.setCursor(0, 0);
  arduboy.pollButtons();
  if (arduboy.justPressed(A_BUTTON))
  {
    player.pos = (Vec2){ fx(64), fx(32) };
  }
  player.vel.x = fx(arduboy.anyPressed(RIGHT_BUTTON) - arduboy.anyPressed(LEFT_BUTTON));
  player.pos += player.vel;

  arduboy.drawCircle(i(player.pos.x), i(player.pos.y), 3, WHITE);
  arduboy.display(CLEAR_BUFFER);
}
