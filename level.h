#ifndef LEVEL_H
#define LEVEL_H
#include <Arduboy2.h>
#include <ArduboyFX.h>
#include "fxmath.h"

#define TILED_HEIGHT (16)
#define TILED_DRAW_WIDTH (16)
#define TILED_DRAW_HEIGHT (8)

enum Tile : uint8_t
{
  GEO_AIR,
  GEO_BRIDGE,
  GEO_BLOCK,
  GEO_SPIKE
};

struct Level
{
  uint8_t* data;
  uint16_t numColumns;
  int16_t firstColumn;
  Vec2 playerSpawn;
  Vec2 cameraSpawn;
};

Tile levelGetTile(const Level* level, int16_t column, uint16_t row);
Tile levelGetTile(const Level* level, Vec2 pos);
void drawLevel(const Level* level);

#endif