#include <stdlib.h>
#include <stdio.h>
#include "raylib.h"
#include "raymath.h"
#include "inputHandler.h"
// #include "bullet.h"
#include "bulletManager.h"
#include "entity.h"
#include "player.h"

void InitPlayer(Player* p, float moveSpeed, Vector2 startPosition, Vector2 dimensions, float fireRate)
{
    p->entity = CreateEntity(moveSpeed, startPosition, dimensions, BLACK);
    p->fireRate = fireRate;
}

void HandlePlayerInput(Player* p)
{
    p->entity->direction = Vector2Normalize(GetInputDirection());
    
    if(GetPlayerShot() && p->__timeToShoot <= 0)
    {
        p->IsShooting = true;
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

void PlayerShoot(Player* p, Bullet* b)
{
    p->IsShooting = false;
    if(p->__timeToShoot <= 0)
    {
        Vector2 shootPosition = (Vector2){p->entity->position.x, p->entity->position.y - (p->entity->dimensions.y * p->entity->pivot.y)};
        printf("Shoot position: {%f, %f}\n", shootPosition.x, shootPosition.y);
        ShootBullet(b, shootPosition);
        p->__timeToShoot = p->fireRate;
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