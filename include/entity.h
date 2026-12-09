#ifndef ENTITY_H
#define ENTITY_H

#include "raylib.h"

typedef struct Collision Collision;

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
} Entity;

Entity* CreateEntity(float speed, Vector2 startPosition, Vector2 dimensions, Color color);
void AssignTextureCoords(Entity* e, Vector2 coords);
bool CheckEntityCollision(Entity* e, Entity* other, Collision* col);
void UpdateEntity(Entity* e);
void DrawEntity(Entity* e);
void DrawEntityHitbox(Entity* e);
void DestroyEntity(Entity* e);

#endif // ENTITY_H