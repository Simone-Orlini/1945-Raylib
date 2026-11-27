#ifndef UTILS_H
#define UTILS_H

typedef struct Entity Entity;

/// @brief Struct that contains the entities that have collided
typedef struct Collision
{
    Entity* right;
    Entity* left;
} Collision;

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

#endif // UTILS_H