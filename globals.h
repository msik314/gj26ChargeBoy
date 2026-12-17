#include <Arduboy2.h>
#include "character.h"
#include "entity.h"
#include "camera.h"

extern Arduboy2 gAb;
extern Camera gCam;
extern EntitySlot entityPool[ENTITY_MAX_COUNT];
extern uint16_t entityAlive;