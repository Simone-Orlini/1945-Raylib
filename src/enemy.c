#include <stdio.h>
#include <stdlib.h>
#include "raylib.h"
#include "bullet.h"
#include "entity.h"
#include "enemy.h"

void InitEnemy(Enemy* e, int moveSpeed, int fireRate, Vector2 dimensions)
{
    Vector2 startPosition = (Vector2){-dimensions.y, rand() % GetScreenWidth()};
    e->entity = CreateEntity(moveSpeed, startPosition, dimensions, BLACK);
    e->fireRate = fireRate;
    AssignTextureCoords(e->entity, (Vector2){4, 4});
    e->entity->direction = (Vector2){0, 1};
}

void UpdateEnemy(Enemy* e)
{
    UpdateEntity(e->entity);

    if(e->__timeToShoot > 0)
    {
        e->__timeToShoot -= GetFrameTime();
    }
    else
    {
        // puts("SHOOT!");
        e->IsShooting = true;
    }
}

void EnemyShoot(Enemy* e, Bullet* b)
{
    e->IsShooting = false;
    if(e->__timeToShoot <= 0)
    {
        Vector2 shootPosition = (Vector2){e->entity->position.x, e->entity->position.y - (e->entity->dimensions.y * e->entity->pivot.y)};
        ShootBullet(b, shootPosition);
        e->__timeToShoot = e->fireRate;        
    }
}

void DrawEnemy(Enemy* e)
{
    DrawEntity(e->entity);
}

void DestroyEnemy(Enemy* e)
{
    DestroyEntity(e->entity);
}