#pragma once

#include <functional>
#include <string>

struct AnimatedValue
{
    double startValue;
    double endValue;

    std::function<void(AnimatedValue* sender, double tNorm, double value)> onValueChanged;

    std::string description = "";

    std::function<double(double start, double end, double tNorm)> easingFunction = Linear;

    static double Linear(double start, double end, double tNorm);

    static double EaseInQuad(double start, double end, double tNorm);

    static double EaseOutQuad(double start, double end, double tNorm);

    static double EaseInOutQuad(double start, double end, double tNorm);

    static double EaseInCubic(double start, double end, double tNorm);

    static double EaseOutCubic(double start, double end, double tNorm);

    static double EaseInOutCubic(double start, double end, double tNorm);
};