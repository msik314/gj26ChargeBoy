#ifndef CHARACTER_H
#define CHARACTER_H
#include "fxmath.h"

enum
{
  FACING_RIGHT,
  FACING_LEFT
};

#define PLAYER_ACCEL (0x0002)
#define PLAYER_DRAG (0x0001)
#define PLAYER_AIR_MOD (0x0008)
#define PLAYER_SPEED (FX1)

#define PLAYER_GRAVITY (0x0002)
#define PLAYER_JUMP (0x0020) // sqrt(2 * g * jump_height)
#define PLAYER_V_TERM (0x0040)

#define PLAYER_SIZE (0x0080)
#define PLAYER_HALF_SIZE (0x0040)

#define PLAYER_CHARGE (32)
#define PLAYER_CHARGE_RESET (16)

#define PLAYER_SLIDE_SPEED (FXHALF)
#define PLAYER_SLIDE_TIME (16)

#define PLAYER_DP_SPEED_H (0x0008)
#define PLAYER_DP_SPEED_V (0x0010)
#define PLAYER_DP_TIME (16)

struct Character
{
  Vec2 pos;
  Vec2 vel;
  uint8_t chargeBack;
  uint8_t chargeDown;
  uint8_t cResetBack;
  uint8_t cResetDown;

  uint8_t slide;
  uint8_t dp;
  uint8_t initialized:1;
  uint8_t facing:1;
  uint8_t grounded:1;
  uint8_t freeFall:1;
};

void initCharacter(Character* c);
void updateCharacter(Character* c);
void drawCharacter(Character* c);

#endif