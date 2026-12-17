#ifndef ENTITY_H
#define ENTITY_H

#include "fxmath.h"

struct Entity
{
  Vec2 pos;
  Vec2 vel;
  uint8_t initialized:1;
  uint8_t facing:1;
  uint8_t grounded:1;
  uint8_t exhausted:1;
};

#endif