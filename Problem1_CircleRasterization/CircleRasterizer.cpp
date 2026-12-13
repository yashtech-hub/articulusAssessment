#include "CircleRasterizer.h"
#include <algorithm>
#include <cmath>
#include <limits>

RasterizeResult CircleRasterizer::rasterize(const GridModel& grid,
                                            const GeometryUtils::Point2D& centerGrid,
                                            double radiusGrid)
{
    RasterizeResult result;
    if (radiusGrid <= GeometryUtils::kEpsilon) {
        return result;
    }

    const double rSq = radiusGrid * radiusGrid;
    double minDist = (std::numeric_limits<double>::max)();
    double maxDist = 0.0;

    // Select each grid point that is the nearest neighbor to the ideal circumference
    // along the dominant axis (row crossing when |dx| >= |dy|, column crossing otherwise).
    // This produces a thin, gap-free rasterization even for off-grid centers.
    for (int i = 0; i < grid.getPointCount(); ++i) {
        const GridModel::GridPoint& pt = grid.getPoint(i);
        const double dx = static_cast<double>(pt.col) - centerGrid.x;
        const double dy = static_cast<double>(pt.row) - centerGrid.y;
        const double absDx = std::abs(dx);
        const double absDy = std::abs(dy);

        bool isNearest = false;
        if (absDx >= absDy) {
            if (absDy <= radiusGrid) {
                const double idealDx = std::sqrt(std::max(0.0, rSq - dy * dy));
                if (std::abs(absDx - idealDx) <= 0.5) {
                    isNearest = true;
                }
            }
        } else {
            if (absDx <= radiusGrid) {
                const double idealDy = std::sqrt(std::max(0.0, rSq - dx * dx));
                if (std::abs(absDy - idealDy) <= 0.5) {
                    isNearest = true;
                }
            }
        }

        if (isNearest) {
            result.selectedIndices.push_back(i);
            const double dist = std::sqrt(dx * dx + dy * dy);
            minDist = std::min(minDist, dist);
            maxDist = std::max(maxDist, dist);
        }
    }

    if (!result.selectedIndices.empty()) {
        result.hasSelection = true;
        result.innerRadiusGrid = minDist;
        result.outerRadiusGrid = maxDist;
    }

    return result;
}
