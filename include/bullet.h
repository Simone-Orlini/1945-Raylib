#ifndef BULLET_H
#define BULLET_H

#include "entity.h"

typedef struct
{
    Entity Entity;
    bool IsShot;

} Bullet;

void InitBullet(Bullet* bullet, float speed, Vector2 direction, Vector2 dimensions);
void UpdateBullet(Bullet* bullet);
void ShootBullet(Bullet* bullet, Vector2 position);
void DestroyBullet(Bullet* bullet);

#endif // BULLET_H