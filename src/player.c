#include <stdlib.h>
#include <stdio.h>
#include "raylib.h"
#include "raymath.h"
#include "inputHandler.h"
// #include "bullet.h"
#include "bulletManager.h"
#include "entity.h"
#include "player.h"

Player* InitPlayer(float moveSpeed, Vector2 startPosition, Vector2 dimensions, float fireRate)
{
    Player* p = malloc(sizeof(Player));

    p->entity = CreateEntity(moveSpeed, startPosition, dimensions, BLACK);

    p->fireRate = fireRate;

    return p;
}

void HandlePlayerInput(Player* p)
{
    p->entity->direction = Vector2Normalize(GetInputDirection());
    
    if(GetPlayerShot())
    {
        p->IsShooting = true;
        p->__timeToShoot = p->fireRate;
    }
    else
    {
        p->IsShooting = false;
    }
}

void UpdatePlayer(Player* p)
{
    UpdateEntity(p->entity);

    if(p->__timeToShoot > 0)
    {
        p->__timeToShoot -= GetFrameTime();
    }

    p->entity->position.x = Clamp(p->entity->position.x, p->entity->dimensions.x * p->entity->pivot.x, GetScreenWidth() - p->entity->dimensions.x * (1 - p->entity->pivot.x));
    p->entity->position.y = Clamp(p->entity->position.y, p->entity->dimensions.y * p->entity->pivot.y, GetScreenHeight() - p->entity->dimensions.y * (1 - p->entity->pivot.y));
}

void PlayerShoot(Player* p, BulletManager* bulletManager)
{
    if(p->__timeToShoot <= 0)
    {
        Bullet* b = PopBullet(bulletManager);
        Vector2 shootPosition = (Vector2){p->entity->position.x, p->entity->position.y - (p->entity->dimensions.y * p->entity->pivot.y)};
        ShootBullet(b, shootPosition);
    }
}

void DrawPlayer(Player* p)
{
    DrawEntity(p->entity);
}

void DestroyPlayer(Player* p)
{
    DestroyEntity(p->entity);
    free(p);
}