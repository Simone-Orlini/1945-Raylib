#include <stdio.h>
#include <stdlib.h>
#include "raylib.h"
#include "utilities.h"
#include "IdManager.h"
#include "entity.h"

Entity CreateEntity(float speed, Vector2 startPosition, Vector2 dimensions, Color color)
{
    Entity newEntity = {0};
    newEntity.pivot = (Vector2){0.5f, 0.5f};
    Rectangle collider = (Rectangle){
        startPosition.x - dimensions.x * newEntity.pivot.x,
        startPosition.y - dimensions.y * newEntity.pivot.y,
        dimensions.x,
        dimensions.y,
    };

    newEntity.id = GetEntityId();
    newEntity.direction = (Vector2){0, 0};
    newEntity.position = (Vector2){startPosition.x, startPosition.y};
    newEntity.dimensions = dimensions;
    newEntity.halfWidth = dimensions.x * 0.5f;
    newEntity.halfHeight = dimensions.y * 0.5f;
    newEntity.speed = speed;
    newEntity.collider = collider;
    newEntity.color = color;
    newEntity.__hasTexture = false;
    newEntity.owner = NULL;

    return newEntity;
}

void SetEntityOwner(Entity* e, void* owner)
{
    e->owner = owner;
}

/// @brief 
/// @param e 
/// @return 
Vector2 calculateDrawPosition(Entity* e)
{
    // Maybe there is a better way to do this then to calculate the pivot offset ¯\_(ツ)_/¯
    return (Vector2){e->position.x - (e->dimensions.x * e->pivot.x), e->position.y - (e->dimensions.y * e->pivot.y)};
}

void AssignTextureCoords(Entity* e, Vector2 coords)
{
    e->textureCoords = coords;
    e->__hasTexture = true;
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

/// @brief Changes the entity's pivot. The new pivot memebers must be between 0 and 1
/// @param e Entity to modify
/// @param newPivot New pivot values
/// @return Success
bool ChangeEntityPivot(Entity* e, Vector2 newPivot)
{
    if(newPivot.x < 0 || newPivot.x > 1) return false;
    if(newPivot.y < 0 || newPivot.y > 1) return false;

    e->pivot = newPivot;
    e->position = (Vector2){e->position.x + e->dimensions.x * newPivot.x, e->position.y + e->dimensions.y * newPivot.y};
    e->collider.x = e->position.x + e->dimensions.x * newPivot.x;
    e->collider.y = e->position.y + e->dimensions.y * newPivot.y;

    return true;
}

void EntityFlipTexture(Entity* e, bool flipH, bool flipV)
{
    e->flipH = flipH;
    e->flipV = flipV;
}

/// @brief Updates the entity position by it's direction and speed
/// @param e Entity to update
void UpdateEntity(Entity* e)
{
    float deltaTime = GetFrameTime();
    Vector2 dir = e->direction;

    e->position.x += dir.x * e->speed * deltaTime;
    e->position.y += dir.y * e->speed * deltaTime;

    Vector2 hitboxPos = calculateDrawPosition(e);

    e->collider.x = hitboxPos.x;
    e->collider.y = hitboxPos.y;
}

/// @brief Draws a rectangle (for now) of the dimensions, position and color of the Entity that has been passed in
/// @param e Entity to draw
/// 
void DrawEntity(Entity* e)
{
    Vector2 drawPosition = calculateDrawPosition(e);
    if(!e->__hasTexture)
    {
        DrawRectangle(drawPosition.x, drawPosition.y, e->dimensions.x, e->dimensions.y, e->color);
        return;
    }

    float xDim = e->flipH ? -e->dimensions.x : e->dimensions.x;
    float yDim = e->flipV ? -e->dimensions.y : e->dimensions.y;

    Rectangle atlasRect = (Rectangle){e->textureCoords.x, e->textureCoords.y, xDim, yDim};
    Texture2D drawText = *GetAtlas();
    DrawTextureRec(drawText, atlasRect, drawPosition, WHITE);
    DrawEntityHitbox(e);
}

void DrawEntityHitbox(Entity* e)
{
    DrawRectangleLines(e->collider.x, e->collider.y, e->collider.width, e->collider.height, RED);
}

/**
 * Destroys the passed entity
 * @param e Entity to destroy
 */
void DestroyEntity(Entity* e)
{
    printf("Unloaded entity %d from memory\n", e->id);
    e->collider = (Rectangle){0};
    e->id = -1;
    e->position = (Vector2){0, 0};
}