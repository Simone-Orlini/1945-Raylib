#ifndef WRLDGEN_H
#define WRLDGEN_H

#include "list.h"

typedef struct WorldGenerator
{
    int xCells;
    int yCells;
    int oceanCellSize;
    int islandCellSize;
    int __topRowPosition;
    float scrollSpeed;
    float __scroll;
    unsigned short* ocean;
    size_t totalCells;
    List islands;
} WorldGenerator;

void GenerateWorld(WorldGenerator* worldGenerator, int oceanCellSize, int islandCellSize, float scrollSpeed);
void UpdateWorld(WorldGenerator* worldGenerator);
void DrawWorld(WorldGenerator* worldGenerator);
Vector2 GetCellCoords(int cellIndex);
void DestroyWorldGenerator(WorldGenerator* worldGenerator);

#endif // WRLDGEN_H