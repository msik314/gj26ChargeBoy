#ifndef ENTITY_H
#define ENTITY_H
#include "fxmath.h"
#include "level.h"

#define ENTITY_MAX_COUNT (16)
#define ENTITY_MAX_SIZE (32)

enum Type
{
  TYPE_CHARACTER,
  TYPE_BULLET,
  TYPE_TARGET,
};

struct Entity
{
  Vec2 pos;
  Vec2 vel;
  uint8_t type:4;
  uint8_t initialized:1;
  uint8_t facing:1;
  uint8_t grounded:1;
  uint8_t exhausted:1;
  uint8_t stunned;
};

struct EntitySlot : Entity
{
  uint8_t buffer[ENTITY_MAX_SIZE - sizeof(Entity)]; 
};

Entity* entityAlloc();
void entityKill(Entity* e);

#endif