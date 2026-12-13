#include "MyCanvas.h"
#include <cmath>
#include <iostream>

namespace
{
    constexpr GLubyte kGrayR = 150;
    constexpr GLubyte kGrayG = 150;
    constexpr GLubyte kGrayB = 150;

    constexpr GLubyte kBlueR = 0;
    constexpr GLubyte kBlueG = 90;
    constexpr GLubyte kBlueB = 240;

    constexpr GLubyte kRedR = 220;
    constexpr GLubyte kRedG = 30;
    constexpr GLubyte kRedB = 30;

    constexpr GLfloat kDefaultLineWidth = 1.3f;
    constexpr GLfloat kThinLineWidth = 1.2f;
    constexpr GLfloat kThickLineWidth = 3.0f;
}

MyCanvas::MyCanvas()
    : _centerGrid{ 0.0, 0.0 }
    , _radiusGrid(0.0)
    , _isDragging(false)
    , _hasCircle(false)
{
}

MyCanvas::~MyCanvas()
{
}

void MyCanvas::resetState()
{
    _grid.clearSelection();
    _radiusGrid = 0.0;
    _hasCircle = false;
    _rasterResult = RasterizeResult{};
}

void MyCanvas::drawGrid()
{
    for (int i = 0; i < _grid.getPointCount(); ++i) {
        const GridModel::GridPoint& pt = _grid.getPoint(i);
        const GeometryUtils::Point2D pos =
            _grid.gridToCanvas(static_cast<double>(pt.col), static_cast<double>(pt.row));
        const GLint px = static_cast<GLint>(std::lround(pos.x));
        const GLint py = static_cast<GLint>(std::lround(pos.y));

        if (pt.selected) {
            drawPoint(px, py, kBlueR, kBlueG, kBlueB);
        } else {
            drawPoint(px, py, kGrayR, kGrayG, kGrayB);
        }
    }
}

void MyCanvas::display()
{
    _grid.updateCanvasSize(static_cast<int>(_width), static_cast<int>(_height));

    clear();
    drawGrid();

    const GeometryUtils::Point2D centerCanvas =
        _grid.gridToCanvas(_centerGrid.x, _centerGrid.y);
    const GLint cx = static_cast<GLint>(std::lround(centerCanvas.x));
    const GLint cy = static_cast<GLint>(std::lround(centerCanvas.y));
    const double spacing = _grid.getSpacing();

    if (_isDragging) {
        const GLuint rPx = static_cast<GLuint>(std::lround(_radiusGrid * spacing));
        if (rPx >= 1) {
            glLineWidth(kThinLineWidth);
            drawCircle(cx, cy, rPx, kBlueR, kBlueG, kBlueB);
            glLineWidth(kDefaultLineWidth);
        }
    } else if (_hasCircle) {
        // Draw inner and outer bounding circles first in thin red.
        if (_rasterResult.hasSelection) {
            const GLuint innerPx =
                static_cast<GLuint>(std::lround(_rasterResult.innerRadiusGrid * spacing));
            const GLuint outerPx =
                static_cast<GLuint>(std::lround(_rasterResult.outerRadiusGrid * spacing));

            glLineWidth(kThinLineWidth);
            if (innerPx >= 1) {
                drawCircle(cx, cy, innerPx, kRedR, kRedG, kRedB);
            }
            if (outerPx >= 1) {
                drawCircle(cx, cy, outerPx, kRedR, kRedG, kRedB);
            }
        }

        // Draw original user-specified circle in thick blue.
        const GLuint origPx = static_cast<GLuint>(std::lround(_radiusGrid * spacing));
        if (origPx >= 1) {
            glLineWidth(kThickLineWidth);
            drawCircle(cx, cy, origPx, kBlueR, kBlueG, kBlueB);
        }
        glLineWidth(kDefaultLineWidth);
    }

    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON) {
        return;
    }

    _grid.updateCanvasSize(static_cast<int>(_width), static_cast<int>(_height));

    if (state == GLUT_DOWN) {
        resetState();
        // Preserve exact mouse-down coordinates in continuous logical grid space (no snapping).
        _centerGrid = _grid.canvasToGrid(static_cast<double>(x), static_cast<double>(y));
        _isDragging = true;
    } else if (state == GLUT_UP && _isDragging) {
        const GeometryUtils::Point2D edgeGrid =
            _grid.canvasToGrid(static_cast<double>(x), static_cast<double>(y));
        _radiusGrid = GeometryUtils::distance(_centerGrid, edgeGrid);
        _isDragging = false;

        if (_radiusGrid * _grid.getSpacing() >= 1.0) {
            _rasterResult = CircleRasterizer::rasterize(_grid, _centerGrid, _radiusGrid);
            for (int idx : _rasterResult.selectedIndices) {
                _grid.setSelected(idx, true);
            }
            _hasCircle = true;

            std::cout << "Rasterized circle: center=(" << _centerGrid.x << ", " << _centerGrid.y
                      << "), radius=" << _radiusGrid
                      << ", highlighted=" << _rasterResult.selectedIndices.size()
                      << ", r_inner=" << _rasterResult.innerRadiusGrid
                      << ", r_outer=" << _rasterResult.outerRadiusGrid << std::endl;
        } else {
            resetState();
        }
    }

    refresh();
}

void MyCanvas::onMouseMotion(int x, int y)
{
    if (!_isDragging) {
        return;
    }

    _grid.updateCanvasSize(static_cast<int>(_width), static_cast<int>(_height));
    const GeometryUtils::Point2D currentGrid =
        _grid.canvasToGrid(static_cast<double>(x), static_cast<double>(y));
    _radiusGrid = GeometryUtils::distance(_centerGrid, currentGrid);
    refresh();
}

void MyCanvas::onKeyboard(unsigned char key, int x, int y)
{
    (void)x;
    (void)y;
    if (key == 27) { // ESC
        exit(0);
    }
}
