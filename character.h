#ifndef CHARACTER_H
#define CHARACTER_H
#include "fxmath.h"

enum
{
  FACING_RIGHT,
  FACING_LEFT
};

#define PLAYER_ACCEL (0x0020)
#define PLAYER_DRAG (0x0010)
#define PLAYER_AIR_MOD (0x0040)
#define PLAYER_SPEED (FX1)
#define PLAYER_SLIDE_SPEED (FXHALF)
#define PLAYER_SLIDE_TIME (16)

struct Character
{
  Vec2 pos;
  Vec2 vel;
  uint8_t chargeBack;
  uint8_t changeDown;
  uint8_t slide;
  uint8_t initialized:1;
  uint8_t facing:1;
  uint8_t grounded:1;
};

void initCharacter(Character* c);
void updateCharacter(Character* c);
void drawCharacter(Character* c);

#endif