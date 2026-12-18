#include <Arduboy2.h>
#include "character.h"
#include "entity.h"
#include "camera.h"
#include "level.h"

extern Arduboy2 gAb;
extern Camera gCam;
extern EntitySlot entityPool[ENTITY_MAX_COUNT];
extern uint16_t entityAlive;
extern Level gLevel;
extern bool resetFlag;

extern PROGMEM const uint8_t tileData[];
extern PROGMEM const uint16_t tileColumnCount;

extern PROGMEM const uint8_t spriteData[];
extern PROGMEM const uint16_t spriteCount;

extern PROGMEM const Vec2 playerSpawn;
extern PROGMEM const Vec2 cameraSpawn;