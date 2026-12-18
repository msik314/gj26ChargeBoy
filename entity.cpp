#include <Arduboy2.h>
#include "entity.h"

EntitySlot entityPool[ENTITY_MAX_COUNT];
uint16_t entityAlive;

static inline int16_t fls(uint16_t x)
{
  if (!x) return -1;
  int16_t n = 0;
  if ((x & 0x00FF) == 0) { n += 8; x >>= 8; }
  if ((x & 0x000F) == 0) { n += 4; x >>= 4; }
  if ((x & 0x0003) == 0) { n += 2; x >>= 2; }
  if ((x & 0x0001) == 0) { n += 1; }
  return n;
}

Entity* entityAlloc()
{
  int16_t freeSlot = fls(~entityAlive);
  Serial.println(freeSlot);
  if (freeSlot >= 0)
  {
    entityAlive |= (1 << freeSlot);
    return (Entity*)&entityPool[freeSlot];
  }
  return NULL;
}

void entityKill(Entity* e)
{
  if (!e) return;

  ptrdiff_t idx = (EntitySlot*)e - entityPool;
  if (idx >= 0 && idx < 16)
  {
    entityAlive &= ~(1 << idx);
  }
}