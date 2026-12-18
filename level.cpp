#include "level.h"

#include <Arduboy2.h>
#include <ArduboyFX.h>
#include "globals.h"
#include "fxmath.h"
#include "camera.h"

#include "bgSprites.hpp"

#define LEVEL_COLUMN_BYTES (TILED_HEIGHT / 4)

static inline constexpr uint16_t _col_index(uint16_t x) { return x * LEVEL_COLUMN_BYTES; }
static inline constexpr uint16_t _index(uint16_t x, uint16_t y) { return x * LEVEL_COLUMN_BYTES + (y >> 2); }
static inline constexpr uint16_t _shift(uint16_t y) { return (y & 0x3) * 2;}

static inline constexpr _clamp(int16_t x, int16_t low, int16_t high) { return min(max(x, low), high); }

Tile levelGetTile(const Level* level, int16_t column, uint16_t row)
{
  column = _clamp(column, level->firstColumn, level->numColumns - 1);
  row = _clamp(row, 0, TILED_HEIGHT - 1);
  return (Tile)((pgm_read_byte(level->data + _index(column - level->firstColumn, row)) >> _shift(row)) & 0x3); 
}

Tile levelGetTile(const Level* level, Vec2 pos)
{
  return  levelGetTile(level, i(pos.x) >> 3, i(pos.y) >> 3);
}

void drawLevel(const Level* level)
{
  int16_t x = i(gCam.x - CAMERA_HALF_WIDTH_FX);
  int16_t y = i(gCam.y - CAMERA_HALF_HEIGHT_FX);

  int16_t col = x >> 3;
  int16_t row = y >> 3;

  x = (col << 3) - x;
  int16_t baseY = (row << 3) - y;
  int16_t cItr = 0;
  int16_t rItr = 0;
  while(cItr <= TILED_DRAW_WIDTH)
  {
    rItr = 0;
    y = baseY;
    while (rItr <= TILED_DRAW_HEIGHT)
    {
      Tile t = levelGetTile(level, col + cItr, row + rItr);
      
      switch(t)
      {
      case GEO_AIR: break;
      case GEO_BRIDGE: gAb.drawBitmap(x, y, sprBridge, 8, 8, WHITE); break;
      case GEO_BLOCK: gAb.drawBitmap(x, y, sprBlock, 8, 8, WHITE); break;
      case GEO_SPIKE: gAb.drawBitmap(x, y, sprSpike, 8, 8, WHITE); break;
      }

      ++rItr;
      y+= 8;
    }

    ++cItr;
    x += 8;
  }
}