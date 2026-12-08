#ifndef BULLET_H
#define BULLET_H

#include "entity.h"

typedef struct
{
    Entity* Entity;
    bool IsShot;

} Bullet;

Bullet* InitBullet(float speed, Vector2 direction, Vector2 dimensions);
void UpdateBullet(Bullet* b);
void ShootBullet(Bullet* b, Vector2 position);
void DestroyBullet(Bullet* b);

#endif // BULLET_H