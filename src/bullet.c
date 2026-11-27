#include <stdlib.h>
#include "raylib.h"
#include "entity.h"
#include "bullet.h"

Bullet* InitBullet(float speed, Vector2 direction, Vector2 dimensions)
{
    Bullet* b = malloc(sizeof(Bullet));
    b->entity = CreateEntity(speed, (Vector2){0, 0}, dimensions, RED);
    b->entity->direction = direction;
    b->IsShot = false;
    return b;
}

void ShootBullet(Bullet* b, Vector2 position)
{
    if(b->IsShot) return;
    b->entity->position = position;
    b->IsShot = true;
    UpdateEntity(b->entity);
}

void UpdateBullet(Bullet* b)
{
    if(!b->IsShot) return;

    if(b->entity->position.x > GetScreenWidth() + b->entity->dimensions.x || b->entity->position.x < -b->entity->dimensions.x)
    {
        b->IsShot = false;
    }
    
    if(b->entity->position.y > GetScreenHeight() + b->entity->dimensions.y || b->entity->position.y < -b->entity->dimensions.y)
    {
        b->IsShot = false;
    }

    UpdateEntity(b->entity);
}

void DrawBullet(Bullet* b)
{
    if(!b->IsShot) return;

    DrawEntity(b->entity);
}

void DestroyBullet(Bullet* b)
{
    DestroyEntity(b->entity);
    free(b);
}