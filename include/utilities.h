#ifndef UTILS_H
#define UTILS_H

typedef struct Entity Entity;

/**
 * Struct that contains the entities that have collided
 */
typedef struct Collision
{
    Entity* right;
    Entity* left;
} Collision;

#endif // UTILS_H