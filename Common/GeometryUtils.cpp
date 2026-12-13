#include "GeometryUtils.h"
#include <algorithm>
#include <cmath>

namespace GeometryUtils
{
    double distanceSquared(const Point2D& a, const Point2D& b)
    {
        const double dx = a.x - b.x;
        const double dy = a.y - b.y;
        return dx * dx + dy * dy;
    }

    double distance(const Point2D& a, const Point2D& b)
    {
        return std::sqrt(distanceSquared(a, b));
    }

    bool solveLinearSystem(std::vector<std::vector<double>> A,
                           std::vector<double> b,
                           std::vector<double>& x)
    {
        const std::size_t n = b.size();
        if (n == 0 || A.size() != n) {
            return false;
        }
        for (std::size_t i = 0; i < n; ++i) {
            if (A[i].size() != n) {
                return false;
            }
        }

        // Forward elimination with partial pivoting to keep numerical error small.
        for (std::size_t col = 0; col < n; ++col) {
            std::size_t pivotRow = col;
            double maxAbs = std::abs(A[col][col]);
            for (std::size_t row = col + 1; row < n; ++row) {
                const double val = std::abs(A[row][col]);
                if (val > maxAbs) {
                    maxAbs = val;
                    pivotRow = row;
                }
            }

            if (maxAbs < kEpsilon || !std::isfinite(maxAbs)) {
                return false;
            }

            if (pivotRow != col) {
                std::swap(A[col], A[pivotRow]);
                std::swap(b[col], b[pivotRow]);
            }

            const double pivot = A[col][col];
            for (std::size_t row = col + 1; row < n; ++row) {
                const double factor = A[row][col] / pivot;
                A[row][col] = 0.0;
                for (std::size_t j = col + 1; j < n; ++j) {
                    A[row][j] -= factor * A[col][j];
                }
                b[row] -= factor * b[col];
            }
        }

        // Back substitution.
        x.assign(n, 0.0);
        for (std::size_t i = n; i-- > 0;) {
            double sum = b[i];
            for (std::size_t j = i + 1; j < n; ++j) {
                sum -= A[i][j] * x[j];
            }
            if (std::abs(A[i][i]) < kEpsilon) {
                return false;
            }
            x[i] = sum / A[i][i];
            if (!std::isfinite(x[i])) {
                return false;
            }
        }

        return true;
    }
}
