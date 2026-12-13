#ifndef GEOMETRY_UTILS_H
#define GEOMETRY_UTILS_H

#include <vector>

namespace GeometryUtils
{
    constexpr double kEpsilon = 1e-9;

    //! Simple 2D floating-point coordinate used across geometry modules.
    struct Point2D
    {
        double x;
        double y;
    };

    //! Compute squared Euclidean distance between two 2D points.
    double distanceSquared(const Point2D& a, const Point2D& b);

    //! Compute Euclidean distance between two 2D points.
    double distance(const Point2D& a, const Point2D& b);

    //! Solve linear system A * x = b using Gaussian elimination with partial pivoting.
    //! Returns false if the matrix is singular or numerically unstable.
    bool solveLinearSystem(std::vector<std::vector<double>> A,
                           std::vector<double> b,
                           std::vector<double>& x);
}

#endif // GEOMETRY_UTILS_H
