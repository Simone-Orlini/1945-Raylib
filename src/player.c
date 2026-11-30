#include <stdlib.h>
#include "raylib.h"
#include "raymath.h"
#include "inputHandler.h"
#include "bullet.h"
#include "entity.h"
#include "player.h"

Player* InitPlayer(float moveSpeed, Vector2 startPosition, Vector2 dimensions)
{
    Player* p = malloc(sizeof(Player));

    p->entity = CreateEntity(moveSpeed, startPosition, dimensions, BLACK);

    return p;
}

void HandlePlayerInput(Player* p)
{
    p->entity->direction = Vector2Normalize(GetInputDirection());
    
    if(GetPlayerShot())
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
    bool borderRight = p->entity->position.x + (p->entity->dimensions.x * p->entity->pivot.x) >= 800;
    bool borderLeft = p->entity->position.x - (p->entity->pivot.x * p->entity->dimensions.x) <= 0;
    bool borderUp = p->entity->position.y - (p->entity->pivot.y * p->entity->dimensions.y) <= 0;
    bool borderDown = p->entity->position.y + (p->entity->dimensions.y * p->entity->pivot.y) >= 450;

    if(borderLeft && p->entity->direction.x < 0 || borderRight && p->entity->direction.x > 0)
    {
        p->entity->direction.x = 0;
    }
    
    if(borderUp && p->entity->direction.y < 0 || borderDown && p->entity->direction.y > 0)
    {
        p->entity->direction.y = 0;
    }

    UpdateEntity(p->entity);
}

void PlayerShoot(Player* p, Bullet* b)
{
    Vector2 shootPosition = (Vector2){p->entity->position.x, p->entity->position.y - (p->entity->dimensions.y * p->entity->pivot.y)};
    ShootBullet(b, shootPosition);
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