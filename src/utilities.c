#include <stdlib.h>
#include <stdio.h>
#include "utilities.h"

UtilityData utilityData;

void InitAtlas(const char* atlasPath)
{
    utilityData.atlas = LoadTexture(atlasPath);
    if(utilityData.atlas.id == 0)
    {
        printf("ERROR: Failed to load the atlas texture. Path was %s\n", atlasPath);
    }
}

int ClampInt(int value, int max, int min)
{
    if(value > max)
    {
        return max;
    }
    else if(value < min)
    {
        return min;
    }
    else
    {
        return value;
    }
}

float ClampFloat(float value, float max, float min)
{
    if(value > max)
    {
        return max;
    }
    else if(value < min)
    {
        return min;
    }
    else
    {
        return value;
    }
}

double ClampDouble(double value, double max, double min)
{
    if(value > max)
    {
        return max;
    }
    else if(value < min)
    {
        return min;
    }
    else
    {
        return value;
    }
}

float Ceil(float value)
{
    int cmpVal = (int)value;

    if(value > cmpVal)
    {
        return cmpVal + 1;
    }

    return cmpVal;
}

float Floor(float value)
{
    int intVal = (int)value;
    return (float)intVal;
}

Texture2D* GetAtlas()
{
    return &utilityData.atlas;
}

void FreeAtlas()
{
    UnloadTexture(utilityData.atlas);
}