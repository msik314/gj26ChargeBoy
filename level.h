#ifndef LEVEL_H
#define LEVEL_H
#include <Arduboy2.h>
#include <ArduboyFX.h>
#include "fxmath.h"

#define LEVEL_HEIGHT (128)
#define WINDOW_WIDTH (256)
#define TILED_WIDTH (32)
#define TILED_HEIGHT (16)

enum Tile : uint8_t
{
  GEO_AIR,
  GEO_BRIDGE,
  GEO_BLOCK,
  GEO_SPIKE
};

struct Level
{
  uint24_t geoPtr;
  uint16_t numColumns;
  Vec2 origin;
  Vec2 playerSpawn;
  Vec2 cameraSpawn;
};

void levelLoad(Level* level, uint24_t address);
void levelFill(const Level* level, uint16_t dataColumn);
void levelFillColumn(const Level* level, uint16_t dataColumn, uint16_t bufferColumn);
Tile levelGetTile(uint16_t x, uint16_t y);

#endif