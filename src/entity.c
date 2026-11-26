#include <stdlib.h>
#include "raylib.h"
#include "utilities.h"
#include "IdManager.h"
#include "entity.h"

Entity* CreateEntity(float speed, Vector2 startPosition, Vector2 dimensions, Color color)
{
    Rectangle collider = (Rectangle){
        startPosition.x,
        startPosition.y,
        dimensions.x,
        dimensions.y,
    };

    Entity* newEntity = malloc(sizeof(Entity));

    newEntity->id = GetEntityId();
    newEntity->position = startPosition;
    newEntity->dimensions = dimensions;
    newEntity->speed = speed;
    newEntity->collider = collider;
    newEntity->color = color;
    newEntity->direction = (Vector2){0, 0};

    return newEntity;
}

/**
 * Checks weather two entities have collided. If a collision occurs, the collision struct will be populated
 * @param e Main entity
 * @param other Entity to check against
 * @returns True if a collision occurs, false otherwise. If a collision occurs the collision input will be populated.
 */
bool CheckEntityCollision(Entity* e, Entity* other, Collision* col)
{
    bool collision = CheckCollisionRecs(e->collider, other->collider);

    if(collision)
    {
        col->left = e;
        col->right = other;
    }

    return collision;
}

Vector2 GetHalfDimensions(Entity e)
{
    return (Vector2){e.dimensions.x * 0.5f, e.dimensions.y * 0.5f};
}

/**
 * Updates the entity position by it's direction and speed
 * @param e Entity to update
 */
void UpdateEntity(Entity* e)
{
    float deltaTime = GetFrameTime();
    Vector2 dir = e->direction;

    e->position.x += dir.x * e->speed * deltaTime;
    e->position.y += dir.y * e->speed * deltaTime;
}

/**
 * Draws a rectangle (for now) of the dimensions, position and color of the Entity that has been passed in
 * @param e Entity to draw
 */
void DrawEntity(Entity* e)
{
    DrawRectangle(e->position.x, e->position.y, e->dimensions.x, e->dimensions.y, e->color);
}

/**
 * Frees the memory allocated to the passed entity
 * @param e Entity to destroy
 */
void DestroyEntity(Entity* e)
{
    free(e);
}