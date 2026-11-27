#include "utilities.h"

int ClampInt(int value, int max, int min)
{
    return (value > max ? max : value) < min ? min : value;
}

float ClampFloat(float value, float max, float min)
{
    return (value > max ? max : value) < min ? min : value;
}

double ClampDouble(double value, double max, double min)
{
    return (value > max ? max : value) < min ? min : value;
}