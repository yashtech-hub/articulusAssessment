#ifndef GRID_MODEL_H
#define GRID_MODEL_H

#include "GeometryUtils.h"
#include <vector>

//! Represents a 20x20 grid of points with a clean separation between:
//!   - Logical grid space: (col, row) coordinates in [0, 19] x [0, 19]
//!   - Canvas pixel space: (px, py) coordinates in the window
class GridModel
{
public:
    static constexpr int kGridSize = 20;
    static constexpr int kTotalPoints = kGridSize * kGridSize;
    static constexpr double kMarginRatio = 0.08;
    static constexpr double kClickThresholdFactor = 0.45;

    struct GridPoint
    {
        int row;
        int col;
        bool selected;
    };

    GridModel();

    //! Recalculate centered square grid placement when the canvas initializes or resizes.
    void updateCanvasSize(int width, int height);

    //! Convert logical grid coordinates (gx, gy) into canvas pixel coordinates.
    GeometryUtils::Point2D gridToCanvas(double gx, double gy) const;

    //! Convert canvas pixel coordinates (px, py) into continuous logical grid coordinates
    //! without snapping to integer grid positions.
    GeometryUtils::Point2D canvasToGrid(double px, double py) const;

    //! Pixel spacing between adjacent grid rows/columns.
    double getSpacing() const;

    //! Total number of grid points (400).
    int getPointCount() const;

    //! Access a grid point by index in [0, 399].
    const GridPoint& getPoint(int index) const;

    //! Set or clear the selection state of a grid point.
    void setSelected(int index, bool selected);

    //! Toggle the selection state of a grid point.
    void toggleSelected(int index);

    //! Reset all 400 grid points to unselected (gray).
    void clearSelection();

    //! Return the index of the nearest grid point within the click threshold,
    //! or -1 if the click is too far from every grid point.
    int findNearestPoint(int px, int py) const;

    //! Collect logical (col, row) coordinates of all currently selected points.
    std::vector<GeometryUtils::Point2D> getSelectedGridPoints() const;

private:
    std::vector<GridPoint> _points;
    double _originX;
    double _originY;
    double _spacing;
};

#endif // GRID_MODEL_H
