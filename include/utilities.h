#ifndef UTILS_H
#define UTILS_H

#include "raylib.h"

typedef struct Entity Entity;

/// @brief Struct that contains the entities that have collided
typedef struct Collision
{
    Entity* right;
    Entity* left;
} Collision;

typedef struct UtilityData
{
    Texture2D atlas;
} UtilityData;

/// @brief Clamps the int value between the max and min values
/// @param value Value to clamp
/// @param max Maximum value
/// @param min Minimum value
/// @return New value clamped between max and min
int ClampInt(int value, int max, int min);

/// @brief Clamps the float value between the max and min values
/// @param value Value to clamp
/// @param max Maximum value
/// @param min Minimum value
/// @return New value clamped between max and min
float ClampFloat(float value, float max, float min);

/// @brief Clamps the double value between the max and min values
/// @param value Value to clamp
/// @param max Maximum value
/// @param min Minimum value
/// @return New value clamped between max and min
double ClampDouble(double value, double max, double min);

/// @brief 
/// @param value 
/// @return 
float Ceil(float value);

float Floor(float value);

void InitAtlas(const char* atlasPath);
Texture2D* GetAtlas();
void FreeAtlas();

#endif // UTILS_H