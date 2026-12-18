#include "level.h"
#include <Arduboy2.h>
#include <ArduboyFX.h>
#include "fxmath.h"
#include "camera.h"

uint8_t gLevelWindow[TILED_WIDTH * TILED_HEIGHT / 4];

#define LEVEL_COLUMN_BYTES (TILED_HEIGHT / 4)

static inline constexpr uint16_t _col_index(uint16_t x) { return x * LEVEL_COLUMN_BYTES; }
static inline constexpr uint16_t _index(uint16_t x, uint16_t y) { return x * LEVEL_COLUMN_BYTES + y >> 2; }
static inline constexpr uint16_t _shift(uint16_t y) { return (y & 0x3) << 1;}

void levelLoad(Level* level, uint24_t address)
{
  FX::readDataObject(address, *level);
  FX::readEnd();
}

void levelFill(const Level* level, uint16_t dataColumn)
{
  if (dataColumn >= level->numColumns) return;
  uint24_t readPtr = level->geoPtr + LEVEL_COLUMN_BYTES * dataColumn;
  FX::readDataBytes(readPtr, gLevelWindow, sizeof(gLevelWindow));
  FX::readEnd();
}

void levelFillColumn(const Level* level, uint16_t dataColumn, uint16_t bufferColumn)
{
  if (dataColumn >= level->numColumns) return;
  uint24_t readPtr = level->geoPtr + LEVEL_COLUMN_BYTES * dataColumn;
  FX::readDataBytes(readPtr, gLevelWindow + _col_index(bufferColumn), LEVEL_COLUMN_BYTES);
  FX::readEnd();
}

Tile levelGetTile(uint16_t x, uint16_t y)
{
  return (Tile)((gLevelWindow[_index(x, y)] >> _shift(y)) & 0x3); 
}