#include <stdlib.h>
#include <stdio.h>
#include "raylib.h"
#include "entity.h"
#include "bullet.h"

void InitBullet(Bullet* b, float speed, Vector2 direction, Vector2 dimensions)
{
    b->Entity = CreateEntity(speed, (Vector2){0, 0}, dimensions, RED);
    b->Entity.direction = direction;
    b->IsShot = false;
    AssignTextureCoords(&b->Entity, (Vector2){47, 176});
    SetEntityOwner(&b->Entity, b);
}

void ShootBullet(Bullet* b, Vector2 position)
{
    if(b->IsShot) return;
    b->Entity.position = position;
    b->Entity.collider.x = position.x - (b->Entity.dimensions.x * b->Entity.pivot.x);
    b->Entity.collider.y = position.y - (b->Entity.dimensions.y * b->Entity.pivot.y);
    b->IsShot = true;
}

void UpdateBullet(Bullet* b)
{
    if(!b->IsShot) return;

    if(b->Entity.position.x > GetScreenWidth() + b->Entity.dimensions.x || b->Entity.position.x < -b->Entity.dimensions.x)
    {
        b->IsShot = false;
    }
    
    if(b->Entity.position.y > GetScreenHeight() + b->Entity.dimensions.y || b->Entity.position.y < -b->Entity.dimensions.y)
    {
        b->IsShot = false;
    }

    UpdateEntity(&b->Entity);

    // printf("New bullet position: {%f, %f}\n", b->Entity->position.x, b->Entity->position.y);
}

void DestroyBullet(Bullet* b)
{
    DestroyEntity(&b->Entity);
}