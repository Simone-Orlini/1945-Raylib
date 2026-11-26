#include <stdlib.h>
#include "raylib.h"
#include "entity.h"
#include "bullet.h"

Bullet* InitBullet(float speed, Vector2 direction, Vector2 dimensions)
{
    Bullet* b = malloc(sizeof(Bullet));
    b->entity = CreateEntity(speed, (Vector2){0, 0}, dimensions, RED);
    b->entity->direction = direction;
    return b;
}

void ShootBullet(Bullet* b, Vector2 position)
{
    b->entity->position = position;
    UpdateEntity(b->entity);
}

void DestroyBullet(Bullet* b)
{
    DestroyEntity(b->entity);
    free(b);
}