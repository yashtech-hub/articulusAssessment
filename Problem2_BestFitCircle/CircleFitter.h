#ifndef CIRCLE_FITTER_H
#define CIRCLE_FITTER_H

#include "GeometryUtils.h"
#include <string>
#include <vector>

//! Result of fitting a circle to a set of 2D points.
struct CircleFitResult
{
    GeometryUtils::Point2D center{ 0.0, 0.0 };
    double radius = 0.0;
    bool valid = false;
    std::string errorMessage;
};

//! Fits a circle (x - a)^2 + (y - b)^2 = r^2 to 2D points using algebraic least squares.
class CircleFitter
{
public:
    static CircleFitResult fit(const std::vector<GeometryUtils::Point2D>& points);
};

#endif // CIRCLE_FITTER_H
