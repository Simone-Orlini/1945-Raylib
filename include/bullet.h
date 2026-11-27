#ifndef BULLET_H
#define BULLET_H

typedef struct Entity Entity;

typedef struct Bullet
{
    Entity* entity;
    bool IsShot;

} Bullet;

Bullet* InitBullet(float speed, Vector2 direction, Vector2 dimensions);
void UpdateBullet(Bullet* b);
void ShootBullet(Bullet* b, Vector2 position);
void DrawBullet(Bullet* b);
void DestroyBullet(Bullet* b);

#endif // BULLET_H