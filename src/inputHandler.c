#include "raylib.h"
#include "inputHandler.h"

/**
 * Return a Vector2 containing the direction given by the keys that are being pressed. The values go between -1 and 1. 
 * If both inputs on the same axis are pressed the value on that axis will be 0.
 */
Vector2 GetInputDirection()
{
    Vector2 result = (Vector2){0, 0};

    if(IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) result.y += -1;
    if(IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) result.y += 1;
    if(IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) result.x += -1;
    if(IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) result.x += 1;

    return result;
}

bool GetPlayerShot()
{
    return IsKeyDown(KEY_SPACE);
}