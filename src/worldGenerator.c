#include <stdlib.h>
#include <stdio.h>
#include "raylib.h"
#include "worldGenerator.h"
#include "utilities.h"

void GenerateWorld(WorldGenerator* wg, int oceanCellSize, int islandCellSize)
{
    int vCells = Ceil((float)GetScreenHeight() / oceanCellSize);
    int hCells = Ceil((float)GetScreenWidth() / oceanCellSize);

    printf("Vertical cells: %d\nHorizontal cells: %d\n", vCells, hCells);

    wg->xCells = hCells;
    wg->yCells = vCells;
    wg->islandCellSize = islandCellSize;
    wg->oceanCellSize = oceanCellSize;
    int totalCells = vCells * hCells;

    wg->ocean = malloc(sizeof(int) * totalCells);

    for(int i = 0; i < totalCells; ++i)
    {
        wg->ocean[i] = rand() % 2; // Value between 0 and 1
    }

    wg->totalCells = totalCells;
}

void DrawWorld(WorldGenerator* wg)
{
    for(int y = 0; y < wg->yCells; ++y)
    {
        for(int x = 0; x < wg->xCells; ++x)
        {
            Vector2 drawPos = (Vector2){x * wg->oceanCellSize, y * wg->oceanCellSize};
            Vector2 rectPos = GetCellCoords(wg->ocean[y * wg->xCells + x]);
            Rectangle drawRect = (Rectangle){rectPos.x, rectPos.y, wg->oceanCellSize, wg->oceanCellSize};
            DrawTextureRec(*GetAtlas(), drawRect, drawPos, WHITE);
        }
    }
}

/// @brief Gets the cell index and returns the coords on the atlas
/// @param cellIndex 
/// @return Coordinates of the cell inside the atlas
Vector2 GetCellCoords(int cellIndex)
{
    switch(cellIndex)
    {
        case 0:
            return (Vector2){268, 367};
        case 1:
            return (Vector2){301, 367};
        default:
            return (Vector2){268, 367};
    }
}

void DestroyWorldGenerator(WorldGenerator* wg)
{
    free(wg->ocean);
    free(wg);
}