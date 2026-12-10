#include <stdlib.h>
#include "raylib.h"
#include "island.h"
#include "utilities.h"

Vector2 GetTextureCoords(unsigned short islandType)
{
    switch(islandType)
    {
        case 0:
            return (Vector2){103, 499};
        case 1:
            return (Vector2){168, 499};
        case 2:
            return (Vector2){233, 499};
        default:
            return (Vector2){103, 499};
    }
}

void InitIsland(Island* island, int islandSize, float scrollSpeed)
{
    island->islandType = rand() % 3;
    island->position = (Vector2){0, 0};
    island->__scroll = 0;
    island->dimensions = islandSize;
    island->scrollSpeed = scrollSpeed;
}

void UpdateIsland(Island* island)
{
    island->__scroll += island->scrollSpeed * GetFrameTime();
}

void DrawIsland(Island* island)
{
    Texture2D atlas = *GetAtlas();
    Vector2 textureCoords = GetTextureCoords(island->islandType);
    Rectangle drawRect = (Rectangle){textureCoords.x, textureCoords.y, island->dimensions, island->dimensions};
    Vector2 drawPos = (Vector2){island->position.x, island->position.y + island->__scroll};
    DrawTextureRec(atlas, drawRect, drawPos, WHITE);
}