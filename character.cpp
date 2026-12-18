#include "globals.h"
#include "character.h"
#include "chSprites.hpp"
#include "level.h"
#include "bullet.h"
#include "target.h"

void initCharacter(Character* c, Vec2 pos)
{
  c->type = TYPE_CHARACTER;
  c->pos = pos;
  c->vel = (Vec2){ fx(), fx() };
  c->chargeBack = 0;
  c->chargeDown = 0;
  c->cResetBack = 0;
  c->cResetDown = 0;

  c->slide = 0;
  c->initialized = 1;
  c->facing = FACING_RIGHT;
  c->grounded = 0;
  c->exhausted = 1;
}

void updateCharacter(Character* c)
{
  // INPUT/STATE
  int16_t inp = c->stunned ? 0 : gAb.anyPressed(RIGHT_BUTTON) - gAb.anyPressed(LEFT_BUTTON);
  bool downPressed = !c->stunned && gAb.anyPressed(DOWN_BUTTON);
  bool backPressed = !c->stunned && inp && (inp < 0) != c->facing;
  bool forwardPressed = !c->stunned && inp && (inp < 0) == c->facing;
  bool upPressed = !c->stunned && gAb.anyPressed(UP_BUTTON);

  if (c->stunned > 0)
  {
    --c->stunned;
  }
  
  if (downPressed)
  {
    c->chargeDown = min(c->chargeDown + 1, PLAYER_CHARGE);
    c->cResetDown = 0;
  }
  else if(c->chargeDown && ++(c->cResetDown) >= PLAYER_CHARGE_RESET)
  {
    c->chargeDown = 0;
    c->cResetDown = 0;
  }

  if (backPressed)
  {
    c->chargeBack = min(c->chargeBack + 1, PLAYER_CHARGE);
    c->cResetBack = 0;
  }
  else if(c->chargeBack && ++(c->cResetBack) >= PLAYER_CHARGE_RESET)
  {
    c->chargeBack = 0;
    c->cResetBack = 0;
  }

  Vec2 accel = { FX0, FX0 };
  if (c->chargeBack >= PLAYER_CHARGE && forwardPressed && !backPressed && gAb.justPressed(B_BUTTON))
  {
    Fx16 off = (c->facing == FACING_RIGHT) ? PLAYER_HALF_SIZE : -PLAYER_HALF_SIZE;
    createBullet(c->pos + (Vec2){ off, FX0 }, c->facing);

    c->chargeBack = 0;
    c->cResetBack = 0;
  }
  else if (c->chargeDown >= PLAYER_CHARGE && upPressed && !downPressed && gAb.justPressed(B_BUTTON))
  {
    c->dp = PLAYER_DP_TIME;
    c->chargeDown = 0;
    c->cResetDown = 0;
  }
  else if (!c->stunned && !c->dp && !downPressed && gAb.justPressed(B_BUTTON))
  {
    c->punch = PLAYER_PUNCH_TIME;
    Fx16 off = (c->facing == FACING_RIGHT) ? PLAYER_HALF_SIZE : -PLAYER_HALF_SIZE;
    Vec2 center = {c->pos.x + off, c->pos.y};
    uint16_t e = entityAlive;
    for (int16_t i = 0; e; ++i)
    {
      if (e & 1)
      {
        Entity* ent = (Entity*)&entityPool[i];
        if (ent->type == TYPE_TARGET)
        {
          targetTest((Target*)ent, center, (Vec2){PLAYER_HALF_SIZE, PLAYER_HALF_SIZE});
        }
      }
      e >>= 1;
    }
  }

  if (c->grounded)
  {
    if(gAb.justPressed(A_BUTTON))
    {
      c->vel.y -= PLAYER_JUMP;
      c->slide = 0;
    }
    if(downPressed && gAb.justPressed(B_BUTTON))
    {
      c->slide = PLAYER_SLIDE_TIME;
    }
  }

  if (c->punch > 0)
  {
    --c->punch;
  }
  accel.y = gAb.anyPressed(A_BUTTON) ? mul(FXHALF, PLAYER_GRAVITY) : PLAYER_GRAVITY;

  if (c->dp > 0)
  {
    c->vel.x = (c->facing == FACING_LEFT) ? -PLAYER_DP_SPEED_H : PLAYER_DP_SPEED_H;
    c->vel.y = -PLAYER_DP_SPEED_V;
    --(c->dp);
    c->slide = 0;
    c->exhausted = 1;

    uint16_t e = entityAlive;
    for (int16_t i = 0; e; ++i)
    {
      if (e & 1)
      {
        Entity* ent = (Entity*)&entityPool[i];
        if (ent->type == TYPE_TARGET)
        {
          targetTest((Target*)ent, c->pos, (Vec2){PLAYER_HALF_SIZE, PLAYER_HALF_SIZE});
        }
      }
      e >>= 1;
    }
  }
  else if (c->slide > 0)
  {
    c->vel.x = (c->facing == FACING_LEFT) ? -PLAYER_SLIDE_SPEED : PLAYER_SLIDE_SPEED;
    --(c->slide);
  }
  else
  {
    if ((!downPressed || !c->grounded) && !c->exhausted && inp)
    {
      c->facing = inp < 0;
      accel.x = mul(fx(inp), c->grounded ? PLAYER_ACCEL : mul(PLAYER_AIR_MOD, PLAYER_ACCEL));
    }
    else if (!c->exhausted)
    {
      accel.x = clamp(-c->vel.x, -PLAYER_DRAG, PLAYER_DRAG);
    }
  }
  
  // PHYSICS
  c->pos += c->vel + (FXHALF * accel);
  c->vel.x = clamp(c->vel.x + accel.x, -PLAYER_SPEED, PLAYER_SPEED);
  c->vel.y = min(c->vel.y + accel.y, PLAYER_V_TERM);
  
  bool grounded = false;
  bool reset = c->pos.y > fx((TILED_HEIGHT << 3) + 1);
  if (c->vel.y > FX0)
  {
    Tile t = levelGetTile(&gLevel, c->pos + (Vec2){-PLAYER_HALF_SIZE + FX1, PLAYER_HALF_SIZE});
    bool colliding = (t != GEO_AIR);
    reset = reset || (t == GEO_SPIKE);
    t = levelGetTile(&gLevel, c->pos + (Vec2){PLAYER_HALF_SIZE - FX1, PLAYER_HALF_SIZE});
    colliding = colliding || (t != GEO_AIR);
    reset = reset || (t == GEO_SPIKE);

    if (colliding)
    {
      c->pos.y = ((c->pos.y + PLAYER_HALF_SIZE) & ~(fx(8) - 1)) - PLAYER_HALF_SIZE;
      c->vel.y = FX0;
      grounded = true;
    }
  }
  else if (c->vel.y < FX0)
  {
    Tile t = levelGetTile(&gLevel, c->pos + (Vec2){0, -PLAYER_HALF_SIZE}); // Lenient so the player can jump against right facing walls
    bool colliding = (t == GEO_BLOCK || t == GEO_SPIKE);
    reset = reset || (t == GEO_SPIKE);
   
    if (colliding)
    {
      c->pos.y = ((c->pos.y - PLAYER_HALF_SIZE + fx(7)) & ~(fx(8) - 1)) + PLAYER_HALF_SIZE;
      c->vel.y = FX0;
    }
  }

  if (c->vel.x > FX0)
  {
    Tile t = levelGetTile(&gLevel, c->pos + (Vec2){PLAYER_HALF_SIZE, -PLAYER_HALF_SIZE + FX1});
    bool colliding = (t == GEO_BLOCK || t == GEO_SPIKE);
    reset = reset || (t == GEO_SPIKE);
    t = levelGetTile(&gLevel, c->pos + (Vec2){PLAYER_HALF_SIZE, PLAYER_HALF_SIZE - FX1});
    colliding = colliding || (t == GEO_BLOCK || t == GEO_SPIKE);
    reset = reset || (t == GEO_SPIKE);

    if (colliding)
    {
      c->pos.x = ((c->pos.x + PLAYER_HALF_SIZE) & ~(fx(8) - 1)) - PLAYER_HALF_SIZE;
      c->vel.x = FX0;
    }
  }
  else if (c->vel.x < FX0)
  {
    Tile t = levelGetTile(&gLevel, c->pos + (Vec2){-PLAYER_HALF_SIZE, -PLAYER_HALF_SIZE + FX1});
    bool colliding = (t == GEO_BLOCK || t == GEO_SPIKE);
    reset = reset || (t == GEO_SPIKE);
    t = levelGetTile(&gLevel, c->pos + (Vec2){-PLAYER_HALF_SIZE, PLAYER_HALF_SIZE - FX1});
    colliding = colliding || (t == GEO_BLOCK || t == GEO_SPIKE);
    reset = reset || (t == GEO_SPIKE);

    if (colliding)
    {
      c->pos.x = ((c->pos.x - PLAYER_HALF_SIZE + fx(7)) & ~(fx(8) - 1)) + PLAYER_HALF_SIZE;
      c->vel.x = FX0;
    }
  }

  if (reset) 
  {
    resetFlag = true;
  }

  c->grounded = grounded;
  if (grounded)
  {
    c->exhausted = 0;
  }
}

void drawCharacter(Character* c)
{
  int16_t left = i(c->pos.x - gCam.x - PLAYER_HALF_SIZE + CAMERA_HALF_WIDTH_FX);
  int16_t top = i(c->pos.y - gCam.y - PLAYER_HALF_SIZE + CAMERA_HALF_HEIGHT_FX);

  if (c->dp > 0)
  {
    gAb.drawBitmap(left, top - 4, sprDP, 8, 8, WHITE);
  }

  if (c->punch)
  {
    int16_t off = (c->facing == FACING_RIGHT) ? i(PLAYER_SIZE) : i(-PLAYER_HALF_SIZE); // Account for the width of the player and punch
    gAb.drawBitmap(left + off, top, (c->facing == FACING_LEFT) ? sprPunchLeft : sprPunch, 4, 8, WHITE);
  }

  if (c->slide > 0)
  {
    gAb.drawBitmap(left, top, (c->facing == FACING_LEFT) ? sprChSlideLeft : sprChSlide, 8, 8, WHITE);
  }
  else
  {
    gAb.drawBitmap(left, top, (c->facing == FACING_LEFT) ? sprChStandLeft : sprChStand, 8, 8, WHITE);
  }
}