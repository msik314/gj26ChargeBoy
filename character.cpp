#include "globals.h"
#include "character.h"
#include "chSprites.hpp"

void initCharacter(Character* c)
{
  c->pos = (Vec2){ fx(64), fx(32) };
  c->vel = (Vec2){ fx(), fx() };
}

void updateCharacter(Character* c)
{
  // DEBUG
  if (gAb.justPressed(A_BUTTON))
  {
    c->pos = (Vec2){ fx(64), fx(32) };
  }

  // INPUT/STATE
  Vec2 accel = { FX0, FX0 };
  bool downPressed = gAb.anyPressed(DOWN_BUTTON);
  if (c->grounded && downPressed && gAb.justPressed(B_BUTTON))
  {
    c->slide = PLAYER_SLIDE_TIME;
  }

  if (c->slide > 0)
  {
    c->vel.x = (c->facing == FACING_LEFT) ? -PLAYER_SLIDE_SPEED : PLAYER_SLIDE_SPEED;
    --(c->slide);
  }
  else
  {
    int16_t inp = downPressed ? 0 : gAb.anyPressed(RIGHT_BUTTON) - gAb.anyPressed(LEFT_BUTTON);
    if (inp)
    {
      c->facing = inp < 0;
      accel.x = mul(fx(inp), c->grounded ? PLAYER_ACCEL : mul(PLAYER_AIR_MOD, PLAYER_ACCEL));
    }
    else
    {
      accel.x = c->grounded ?
        clamp(-c->vel.x, -PLAYER_DRAG, PLAYER_DRAG) :
        clamp(-c->vel.x, -mul(PLAYER_AIR_MOD, PLAYER_DRAG), mul(PLAYER_AIR_MOD, PLAYER_DRAG));
    }
  }
  
  // PHYSICS
  c->pos += c->vel + (FXHALF * accel);
  c->vel.x = clamp(c->vel.x + accel.x, -PLAYER_SPEED, PLAYER_SPEED);
  c->grounded = true;
}

void drawCharacter(Character* c)
{
  int16_t left = i(c->pos.x) - 4;
  int16_t top = i(c->pos.y) - 4;
  if (c->slide > 0)
  {
    gAb.drawBitmap(left, top, (c->facing == FACING_LEFT) ? sprChSlideLeft : sprChSlide, 8, 8, WHITE);
  }
  else
  {
    gAb.drawBitmap(left, top, (c->facing == FACING_LEFT) ? sprChStandLeft : sprChStand, 8, 8, WHITE);
  }
}