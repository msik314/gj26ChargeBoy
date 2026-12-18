#ifndef BULLET_H
#define BULLET_H
#include "fxmath.h"
#include "entity.h"

#define BULLET_SPEED (0x0040)
#define BULLET_RADIUS (0x0010)

struct Bullet : Entity{};

void createBullet(Vec2 pos, bool faceLeft);
void initBullet(Bullet* b);
void updateBullet(Bullet* b);
void drawBullet(Bullet* b);

#endif