#include <stdlib.h>
#include "raylib.h"
#include "raymath.h"
#include "inputHandler.h"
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
}

void UpdatePlayer(Player* p)
{
    bool collidingRight = p->entity->position.x + p->entity->dimensions.x >= 800;
    bool collidingLeft = p->entity->position.x <= 0;
    bool collidingUp = p->entity->position.y <= 0;
    bool collidingDown = p->entity->position.y + p->entity->dimensions.y >= 450;

    if(collidingLeft && p->entity->direction.x < 0 || collidingRight && p->entity->dimensions.x > 0)
    {
        p->entity->direction.x = 0;
    }
    
    if(collidingUp && p->entity->direction.y < 0 || collidingDown && p->entity->direction.y > 0)
    {
        p->entity->direction.y = 0;
    }

    UpdateEntity(p->entity);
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