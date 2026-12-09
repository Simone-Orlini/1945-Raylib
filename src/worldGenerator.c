#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "raylib.h"
#include "worldGenerator.h"
#include "utilities.h"

void GenerateWorld(WorldGenerator* wg, int oceanCellSize, int islandCellSize, float scrollSpeed)
{
    // Multiply by 2 for scroll buffer
    int vCells = Ceil((float)GetScreenHeight() / oceanCellSize) * 2;
    int hCells = Ceil((float)GetScreenWidth() / oceanCellSize);

    printf("Vertical cells: %d\nHorizontal cells: %d\n", vCells, hCells);

    wg->xCells = hCells;
    wg->yCells = vCells;
    wg->islandCellSize = islandCellSize;
    wg->oceanCellSize = oceanCellSize;
    wg->scrollSpeed = scrollSpeed;
    wg->__scroll = 0;
    int totalCells = vCells * hCells;

    wg->ocean = malloc(sizeof(int) * totalCells);
    printf("Total cells: %d\n", totalCells);

    for(int i = 0; i < totalCells; ++i)
    {
        wg->ocean[i] = rand() % 2; // Value between 0 and 1
    }

    wg->totalCells = totalCells;
}

void UpdateWorld(WorldGenerator* wg)
{
    wg->__scroll += wg->scrollSpeed * GetFrameTime();
    float windowHeight = GetScreenHeight();

    if(wg->__scroll > windowHeight)
    {
        // Restore the scroll
        wg->__scroll -= windowHeight;

        float halfLength = wg->totalCells * 0.5f;

        // First half of the array
        int* firstHalf = malloc(halfLength);
        memcpy(firstHalf, wg->ocean, halfLength);

        // Second half of the array
        int* secondHalf = malloc(halfLength);
        int startIndex = halfLength;
        memcpy(secondHalf, &wg->ocean[startIndex], halfLength);
        
        // Copy to the main array
        memcpy(wg->ocean, firstHalf, halfLength);
        memcpy(wg->ocean + (int)halfLength, secondHalf, halfLength);
    }
    // printf("Current world scroll: %f\n", wg->__scroll);
}

void DrawWorld(WorldGenerator* wg)
{
    for(int y = wg->yCells; y >= 0; --y)
    {
        for(int x = wg->xCells; x >= 0; --x)
        {
            Vector2 drawPos = (Vector2){x * wg->oceanCellSize, y * wg->oceanCellSize + wg->__scroll};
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