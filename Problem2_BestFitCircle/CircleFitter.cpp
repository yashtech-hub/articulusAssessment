#include "CircleFitter.h"
#include <algorithm>
#include <cmath>

CircleFitResult CircleFitter::fit(const std::vector<GeometryUtils::Point2D>& points)
{
    CircleFitResult result;
    if (points.empty()) {
        result.errorMessage = "No points selected. Click grid points before pressing G.";
        return result;
    }

    // Deduplicate identical points so repeated coordinates do not skew or destabilize the fit.
    std::vector<GeometryUtils::Point2D> uniquePoints;
    uniquePoints.reserve(points.size());
    for (const GeometryUtils::Point2D& p : points) {
        if (!std::isfinite(p.x) || !std::isfinite(p.y)) {
            result.errorMessage = "Invalid non-finite point coordinate.";
            return result;
        }
        bool duplicate = false;
        for (const GeometryUtils::Point2D& q : uniquePoints) {
            if (GeometryUtils::distanceSquared(p, q) <= GeometryUtils::kEpsilon * GeometryUtils::kEpsilon) {
                duplicate = true;
                break;
            }
        }
        if (!duplicate) {
            uniquePoints.push_back(p);
        }
    }

    if (uniquePoints.size() < 3) {
        result.errorMessage = "At least 3 distinct points are required to fit a circle.";
        return result;
    }

    // Center points around their centroid to improve numerical conditioning.
    double meanX = 0.0;
    double meanY = 0.0;
    for (const GeometryUtils::Point2D& p : uniquePoints) {
        meanX += p.x;
        meanY += p.y;
    }
    const double n = static_cast<double>(uniquePoints.size());
    meanX /= n;
    meanY /= n;

    double sumUU = 0.0;
    double sumUV = 0.0;
    double sumVV = 0.0;
    double sumU = 0.0;
    double sumV = 0.0;
    double sumUW = 0.0;
    double sumVW = 0.0;
    double sumW = 0.0;
    double maxCenteredDist = 0.0;

    for (const GeometryUtils::Point2D& p : uniquePoints) {
        const double u = p.x - meanX;
        const double v = p.y - meanY;
        const double w = u * u + v * v;

        sumUU += u * u;
        sumUV += u * v;
        sumVV += v * v;
        sumU += u;
        sumV += v;
        sumUW += u * w;
        sumVW += v * w;
        sumW += w;
        maxCenteredDist = std::max(maxCenteredDist, std::sqrt(w));
    }

    // Solve the 3x3 normal system for u^2 + v^2 + A*u + B*v + C = 0.
    std::vector<std::vector<double>> A = {
        { sumUU, sumUV, sumU },
        { sumUV, sumVV, sumV },
        { sumU,  sumV,  n    }
    };
    std::vector<double> b = { -sumUW, -sumVW, -sumW };
    std::vector<double> sol;

    if (!GeometryUtils::solveLinearSystem(A, b, sol)) {
        result.errorMessage = "Selected points are collinear or numerically degenerate.";
        return result;
    }

    const double uc = -0.5 * sol[0];
    const double vc = -0.5 * sol[1];
    const double radiusSq = uc * uc + vc * vc - sol[2];

    if (!std::isfinite(uc) || !std::isfinite(vc) || !std::isfinite(radiusSq) ||
        radiusSq <= GeometryUtils::kEpsilon) {
        result.errorMessage = "Could not compute a valid positive circle radius.";
        return result;
    }

    const double radius = std::sqrt(radiusSq);
    if (!std::isfinite(radius) ||
        (maxCenteredDist > GeometryUtils::kEpsilon && radius > 1000.0 * maxCenteredDist)) {
        result.errorMessage = "Points are nearly collinear; fitted circle is numerically unstable.";
        return result;
    }

    result.center = GeometryUtils::Point2D{ meanX + uc, meanY + vc };
    result.radius = radius;
    result.valid = true;
    return result;
}
