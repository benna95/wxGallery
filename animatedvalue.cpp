#include "animatedvalue.h"

double AnimatedValue::Linear(double start, double end, double tNorm)
{
    return start + (end - start) * tNorm;
}

double AnimatedValue::EaseInQuad(double start, double end, double tNorm)
{
    return start + (end - start) * tNorm * tNorm;
}

double AnimatedValue::EaseOutQuad(double start, double end, double tNorm)
{
    return start + (end - start) * (1 - (1 - tNorm) * (1 - tNorm));
}

double AnimatedValue::EaseInOutQuad(double start, double end, double tNorm)
{
    if (tNorm < 0.5)
        return start + (end - start) * 2 * tNorm * tNorm;

    return start + (end - start) * (1 - 2 * (1 - tNorm) * (1 - tNorm));
}

double AnimatedValue::EaseInCubic(double start, double end, double tNorm)
{
    return start + (end - start) * tNorm * tNorm * tNorm;
}

double AnimatedValue::EaseOutCubic(double start, double end, double tNorm)
{
    return start + (end - start) *
        (1 - (1 - tNorm) * (1 - tNorm) * (1 - tNorm));
}

double AnimatedValue::EaseInOutCubic(double start, double end, double tNorm)
{
    if (tNorm < 0.5)
        return start + (end - start) * 4 * tNorm * tNorm * tNorm;

    return start + (end - start) *
        (1 - 4 * (1 - tNorm) * (1 - tNorm) * (1 - tNorm));
}