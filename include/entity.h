#ifndef ENTITY_H
#define ENTITY_H

#include "raylib.h"
#include "utilities.h"

typedef struct Entity
{
    int id;
    float speed;
    float halfWidth;
    float halfHeight;
    Vector2 position;
    Vector2 direction;
    Vector2 dimensions;
    Vector2 pivot;
    Vector2 textureCoords;
    Color color;
    Rectangle collider;
    bool __hasTexture;
    bool flipH;
    bool flipV;
    void* owner;
} Entity;

Entity CreateEntity(float speed, Vector2 startPosition, Vector2 dimensions, Color color);
void SetEntityOwner(Entity* entity, void* owner);
void AssignTextureCoords(Entity* entity, Vector2 coords);
bool CheckEntityCollision(Entity* entity, Entity* other, Collision* col);
void EntityFlipTexture(Entity* entity, bool flipH, bool flipV);
void UpdateEntity(Entity* entity);
void DrawEntity(Entity* entity);
void DrawEntityHitbox(Entity* entity);
void DestroyEntity(Entity* entity);

#endif // ENTITY_H