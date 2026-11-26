#ifndef BULLET_H
#define BULLET_H

typedef struct Bullet
{
    Entity* entity;

} Bullet;

Bullet* InitBullet(float speed, Vector2 direction, Vector2 dimensions);
void UpdateBullet(Bullet* b);
void DestroyBullet(Bullet* b);

#endif // BULLET_H