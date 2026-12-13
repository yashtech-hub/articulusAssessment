#include "EllipseFitter.h"
#include <algorithm>
#include <cmath>

EllipseFitResult EllipseFitter::fit(const std::vector<GeometryUtils::Point2D>& points)
{
    EllipseFitResult result;
    if (points.empty()) {
        result.errorMessage = "No points selected. Click grid points before pressing E.";
        return result;
    }

    // Deduplicate identical points.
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

    if (uniquePoints.size() < 5) {
        result.errorMessage = "At least 5 distinct points are required to fit an ellipse.";
        return result;
    }

    // Center coordinates around centroid for numerical stability.
    double meanX = 0.0;
    double meanY = 0.0;
    for (const GeometryUtils::Point2D& p : uniquePoints) {
        meanX += p.x;
        meanY += p.y;
    }
    const double n = static_cast<double>(uniquePoints.size());
    meanX /= n;
    meanY /= n;

    // Fit A*u^2 + B*u*v + C*v^2 + D*u + E*v + F = 0 with trace constraint A + C = 1.
    // Substituting C = 1 - A gives: A*(u^2 - v^2) + B*(u*v) + D*u + E*v + F = -v^2.
    std::vector<std::vector<double>> M(5, std::vector<double>(5, 0.0));
    std::vector<double> rhs(5, 0.0);
    double maxCenteredDist = 0.0;

    for (const GeometryUtils::Point2D& p : uniquePoints) {
        const double u = p.x - meanX;
        const double v = p.y - meanY;
        maxCenteredDist = std::max(maxCenteredDist, std::sqrt(u * u + v * v));

        const double row[5] = { u * u - v * v, u * v, u, v, 1.0 };
        const double yVal = -v * v;

        for (int r = 0; r < 5; ++r) {
            rhs[r] += row[r] * yVal;
            for (int c = 0; c < 5; ++c) {
                M[r][c] += row[r] * row[c];
            }
        }
    }

    std::vector<double> sol;
    if (!GeometryUtils::solveLinearSystem(M, rhs, sol)) {
        result.errorMessage = "Points are degenerate or collinear; cannot fit a unique ellipse.";
        return result;
    }

    const double A = sol[0];
    const double B = sol[1];
    const double C = 1.0 - A;
    const double D = sol[2];
    const double E = sol[3];
    const double F = sol[4];

    // Ellipse discriminant check: 4*A*C - B^2 > 0.
    const double disc = 4.0 * A * C - B * B;
    if (!std::isfinite(disc) || disc <= 1e-7) {
        result.errorMessage = "Fitted conic is not a real ellipse (hyperbolic or parabolic).";
        return result;
    }

    // Recover center in centered coordinates.
    const double uc = (B * E - 2.0 * C * D) / disc;
    const double vc = (B * D - 2.0 * A * E) / disc;
    const double fc = A * uc * uc + B * uc * vc + C * vc * vc + D * uc + E * vc + F;
    const double k = -fc;

    if (!std::isfinite(uc) || !std::isfinite(vc) || !std::isfinite(k) || k <= GeometryUtils::kEpsilon) {
        result.errorMessage = "Fitted ellipse has non-positive scale.";
        return result;
    }

    // Eigenvalues of [[A, B/2], [B/2, C]] give semi-axis lengths.
    const double s = std::sqrt((A - C) * (A - C) + B * B);
    const double lambdaMin = 0.5 * ((A + C) - s);
    const double lambdaMax = 0.5 * ((A + C) + s);

    if (lambdaMin <= GeometryUtils::kEpsilon || lambdaMax <= GeometryUtils::kEpsilon) {
        result.errorMessage = "Fitted ellipse axes are degenerate.";
        return result;
    }

    const double semiMajor = std::sqrt(k / lambdaMin);
    const double semiMinor = std::sqrt(k / lambdaMax);

    if (!std::isfinite(semiMajor) || !std::isfinite(semiMinor) ||
        (maxCenteredDist > GeometryUtils::kEpsilon && semiMajor > 1000.0 * maxCenteredDist)) {
        result.errorMessage = "Points are poorly conditioned; fitted ellipse is unstable.";
        return result;
    }

    result.center = GeometryUtils::Point2D{ meanX + uc, meanY + vc };
    result.semiMajor = semiMajor;
    result.semiMinor = semiMinor;
    result.angleRadians = 0.5 * std::atan2(-B, C - A);
    result.valid = true;
    return result;
}
