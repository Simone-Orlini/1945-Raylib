#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include "raylib.h"
#include "worldGenerator.h"
#include "utilities.h"
#include "island.h"

void GenerateWorld(WorldGenerator* wg, int oceanCellSize, int islandCellSize, float scrollSpeed)
{
    // Multiply by 2 for scroll buffer
    int hCells = (int)Ceil((float)GetScreenWidth() / oceanCellSize);
    int vCells = (int)Ceil((float)GetScreenHeight() / oceanCellSize) + 1;
    
    printf("Vertical cells: %d\nHorizontal cells: %d\n", vCells, hCells);

    wg->xCells = hCells;
    wg->yCells = vCells;
    wg->islandCellSize = islandCellSize;
    wg->oceanCellSize = oceanCellSize;
    wg->scrollSpeed = scrollSpeed;
    wg->__scroll = 0;
    wg->__topRowPosition = 0;
    int totalCells = vCells * hCells;

    wg->ocean = malloc(sizeof(unsigned short) * totalCells);
    printf("Total cells: %d\n", totalCells);

    for(int i = 0; i < totalCells; ++i)
    {
        wg->ocean[i] = rand() % 2; // Value between 0 and 1
    }

    wg->totalCells = totalCells;

    NewList(&wg->islands, sizeof(Island));
}

void UpdateWorld(WorldGenerator* wg)
{
    wg->__scroll += wg->scrollSpeed * GetFrameTime();

    bool generateIsland = (rand() % 100) < 1;

    if(generateIsland)
    {
        Island island;
        InitIsland(&island, wg->islandCellSize);
        AddListItem(&wg->islands, &island);
    }

    while(wg->__scroll >= wg->oceanCellSize)
    {
        wg->__scroll -= wg->oceanCellSize;
        // From bottom rises to the start of the array
        wg->__topRowPosition = (wg->__topRowPosition - 1 + wg->yCells) % wg->yCells;
    }

    for(int i = 0; i < wg->islands.length; ++i)
    {
        UpdateIsland(GetListItem(&wg->islands, i));
    }
}

void DrawWorld(WorldGenerator* wg)
{
    Texture2D atlas = *GetAtlas();
    
    // Draw the ocean
    for(int y = -1; y < wg->yCells; ++y)
    {   
        // Gets the current top row. y + 1 because the loop starts at -1
        int currentRow = (wg->__topRowPosition + (y + 1)) % wg->yCells;
        int rowPosition = currentRow * wg->xCells;
        float yPos = y * wg->oceanCellSize + wg->__scroll;
        
        for(int x = 0; x < wg->xCells; ++x)
        {
            // Calculate array position
            Vector2 rectPos = GetCellCoords(wg->ocean[rowPosition + x]);
            // Calculate texture position
            Rectangle drawRect = (Rectangle){rectPos.x, rectPos.y, (float)wg->oceanCellSize, (float)wg->oceanCellSize};

            // Calculate draw position
            Vector2 drawPos = (Vector2){(float)x * wg->oceanCellSize, yPos};
            DrawTextureRec(atlas, drawRect, drawPos, WHITE);
        }
    }

    for(int i = 0; i < wg->islands.length; ++i)
    {
        DrawIsland(GetListItem(&wg->islands, i));
    }
}

/// @brief Gets the cell index and returns the coords on the atlas
/// @param cellIndex Index that indicates the type of cell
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
    wg->ocean = NULL;
}