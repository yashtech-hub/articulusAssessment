#ifndef CIRCLE_RASTERIZER_H
#define CIRCLE_RASTERIZER_H

#include "GeometryUtils.h"
#include "GridModel.h"
#include <vector>

//! Result of rasterizing a continuous circle onto the 20x20 logical grid.
struct RasterizeResult
{
    std::vector<int> selectedIndices;
    double innerRadiusGrid = 0.0;
    double outerRadiusGrid = 0.0;
    bool hasSelection = false;
};

//! Rasterizes a continuous circle (in logical grid coordinates) onto the 20x20 grid
//! and computes the bounding inner and outer circle radii of the selected points.
class CircleRasterizer
{
public:
    static RasterizeResult rasterize(const GridModel& grid,
                                     const GeometryUtils::Point2D& centerGrid,
                                     double radiusGrid);
};

#endif // CIRCLE_RASTERIZER_H
