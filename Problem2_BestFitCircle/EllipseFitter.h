#ifndef ELLIPSE_FITTER_H
#define ELLIPSE_FITTER_H

#include "GeometryUtils.h"
#include <string>
#include <vector>

//! Result of fitting a 2D ellipse to a set of points.
struct EllipseFitResult
{
    GeometryUtils::Point2D center{ 0.0, 0.0 };
    double semiMajor = 0.0;
    double semiMinor = 0.0;
    double angleRadians = 0.0;
    bool valid = false;
    std::string errorMessage;
};

//! Fits a general 2D ellipse A*x^2 + B*x*y + C*y^2 + D*x + E*y + F = 0
//! using trace-normalized (A + C = 1) algebraic least squares.
class EllipseFitter
{
public:
    static EllipseFitResult fit(const std::vector<GeometryUtils::Point2D>& points);
};

#endif // ELLIPSE_FITTER_H
