#include "GridModel.h"
#include <algorithm>
#include <cmath>

GridModel::GridModel()
    : _originX(40.0)
    , _originY(40.0)
    , _spacing(20.0)
{
    _points.reserve(kTotalPoints);
    for (int row = 0; row < kGridSize; ++row) {
        for (int col = 0; col < kGridSize; ++col) {
            _points.push_back(GridPoint{ row, col, false });
        }
    }
}

void GridModel::updateCanvasSize(int width, int height)
{
    if (width <= 0 || height <= 0) {
        return;
    }

    const int minDim = std::min(width, height);
    const double margin = std::max(24.0, minDim * kMarginRatio);
    const double span = std::max(1.0, static_cast<double>(minDim) - 2.0 * margin);

    // Keep uniform X and Y spacing so circles in pixel space remain circles in grid space.
    _spacing = span / static_cast<double>(kGridSize - 1);
    const double gridExtent = _spacing * static_cast<double>(kGridSize - 1);

    _originX = (static_cast<double>(width) - gridExtent) * 0.5;
    _originY = (static_cast<double>(height) - gridExtent) * 0.5;
}

GeometryUtils::Point2D GridModel::gridToCanvas(double gx, double gy) const
{
    return GeometryUtils::Point2D{
        _originX + gx * _spacing,
        _originY + gy * _spacing
    };
}

GeometryUtils::Point2D GridModel::canvasToGrid(double px, double py) const
{
    if (_spacing <= GeometryUtils::kEpsilon) {
        return GeometryUtils::Point2D{ 0.0, 0.0 };
    }
    return GeometryUtils::Point2D{
        (px - _originX) / _spacing,
        (py - _originY) / _spacing
    };
}

double GridModel::getSpacing() const
{
    return _spacing;
}

int GridModel::getPointCount() const
{
    return static_cast<int>(_points.size());
}

const GridModel::GridPoint& GridModel::getPoint(int index) const
{
    return _points[static_cast<std::size_t>(index)];
}

void GridModel::setSelected(int index, bool selected)
{
    if (index >= 0 && index < getPointCount()) {
        _points[static_cast<std::size_t>(index)].selected = selected;
    }
}

void GridModel::toggleSelected(int index)
{
    if (index >= 0 && index < getPointCount()) {
        _points[static_cast<std::size_t>(index)].selected =
            !_points[static_cast<std::size_t>(index)].selected;
    }
}

void GridModel::clearSelection()
{
    for (GridPoint& pt : _points) {
        pt.selected = false;
    }
}

int GridModel::findNearestPoint(int px, int py) const
{
    const GeometryUtils::Point2D click{
        static_cast<double>(px),
        static_cast<double>(py)
    };

    int bestIndex = -1;
    double bestDistSq = _spacing * _spacing * kClickThresholdFactor * kClickThresholdFactor;

    for (int i = 0; i < getPointCount(); ++i) {
        const GridPoint& pt = _points[static_cast<std::size_t>(i)];
        const GeometryUtils::Point2D canvasPt =
            gridToCanvas(static_cast<double>(pt.col), static_cast<double>(pt.row));
        const double distSq = GeometryUtils::distanceSquared(click, canvasPt);
        if (distSq <= bestDistSq) {
            bestDistSq = distSq;
            bestIndex = i;
        }
    }

    return bestIndex;
}

std::vector<GeometryUtils::Point2D> GridModel::getSelectedGridPoints() const
{
    std::vector<GeometryUtils::Point2D> selected;
    for (const GridPoint& pt : _points) {
        if (pt.selected) {
            selected.push_back(GeometryUtils::Point2D{
                static_cast<double>(pt.col),
                static_cast<double>(pt.row)
            });
        }
    }
    return selected;
}
