#ifndef ISLAND_H
#define ISLAND_H

#include "raylib.h"

typedef struct Island
{
    Vector2 position;
    int dimensions;
    unsigned short islandType;
    float scrollSpeed;
    float __scroll;
    
} Island;

void InitIsland(Island* island, int islandSize, float scrollSpeed);
void UpdateIsland(Island* island);
void DrawIsland(Island* island);

#endif // ISLAND_H