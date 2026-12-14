#include <stdio.h>
#include <stdlib.h>
#include "raylib.h"
#include "bullet.h"
#include "entity.h"
#include "enemy.h"
#include "utilities.h"

void InitEnemy(Enemy* e, int moveSpeed, int fireRate, Vector2 dimensions)
{
    Vector2 startPosition = (Vector2){0, 0};
    e->Entity = CreateEntity(moveSpeed, startPosition, dimensions, BLACK);
    EnemyRandomizePosition(e);
    e->FireRate = fireRate;
    AssignTextureCoords(&e->Entity, (Vector2){4, 4});
    e->Entity.direction = (Vector2){0, 1};
    e->__timeToShoot = 0;
    e->IsShooting = false;

    SetEntityOwner(&e->Entity, e);
}

void UpdateEnemy(Enemy* e)
{
    UpdateEntity(&e->Entity);

    if(e->__timeToShoot > 0)
    {
        e->__timeToShoot -= GetFrameTime();
    }
    else
    {
        e->IsShooting = true;
    }
}

void EnemyShoot(Enemy* e, Bullet* b)
{
    if(e->__timeToShoot <= 0)
    {
        e->IsShooting = false;
        Vector2 shootPosition = (Vector2){e->Entity.position.x, e->Entity.position.y + (e->Entity.dimensions.y * e->Entity.pivot.y)};
        ShootBullet(b, shootPosition);
        e->__timeToShoot = e->FireRate;
    }
}

void EnemyRandomizePosition(Enemy* e)
{
    int randX = ClampInt(rand() % GetScreenWidth(), GetScreenWidth() - e->Entity.dimensions.x, e->Entity.dimensions.x);
    int y = -e->Entity.dimensions.y;
    e->Entity.position = (Vector2){randX, y};
}

void DrawEnemy(Enemy* e)
{
    DrawEntity(&e->Entity);
}

void DestroyEnemy(Enemy* e)
{
    DestroyEntity(&e->Entity);
}