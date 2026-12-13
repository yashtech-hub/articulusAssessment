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

    constexpr GLubyte kGreenR = 20;
    constexpr GLubyte kGreenG = 155;
    constexpr GLubyte kGreenB = 70;

    constexpr GLfloat kDefaultLineWidth = 1.3f;
    constexpr GLfloat kFitLineWidth = 2.5f;
}

MyCanvas::MyCanvas()
    : _hasCircleFit(false)
    , _hasEllipseFit(false)
{
}

MyCanvas::~MyCanvas()
{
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

void MyCanvas::drawFittedEllipse(const EllipseFitResult& ellipse)
{
    static const int kNumSlices = 96;
    static const double kTwoPi = 2.0 * std::atan2(0.0, -1.0);

    const GeometryUtils::Point2D centerCanvas =
        _grid.gridToCanvas(ellipse.center.x, ellipse.center.y);
    const double spacing = _grid.getSpacing();
    const double a = ellipse.semiMajor * spacing;
    const double b = ellipse.semiMinor * spacing;
    const double cosTheta = std::cos(ellipse.angleRadians);
    const double sinTheta = std::sin(ellipse.angleRadians);

    glColor3ub(kGreenR, kGreenG, kGreenB);
    glLineWidth(kFitLineWidth);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < kNumSlices; ++i) {
        const double t = (kTwoPi * i) / kNumSlices;
        const double localX = a * std::cos(t);
        const double localY = b * std::sin(t);

        const double px = centerCanvas.x + (localX * cosTheta - localY * sinTheta);
        const double py = centerCanvas.y + (localX * sinTheta + localY * cosTheta);
        const double glY = static_cast<double>(_height) - py;
        glVertex2f(static_cast<GLfloat>(px + 0.5), static_cast<GLfloat>(glY + 0.5));
    }
    glEnd();
    glLineWidth(kDefaultLineWidth);
}

void MyCanvas::display()
{
    _grid.updateCanvasSize(static_cast<int>(_width), static_cast<int>(_height));

    clear();
    drawGrid();

    if (_hasCircleFit && _circleFit.valid) {
        const GeometryUtils::Point2D centerCanvas =
            _grid.gridToCanvas(_circleFit.center.x, _circleFit.center.y);
        const GLint cx = static_cast<GLint>(std::lround(centerCanvas.x));
        const GLint cy = static_cast<GLint>(std::lround(centerCanvas.y));
        const GLuint rPx =
            static_cast<GLuint>(std::lround(_circleFit.radius * _grid.getSpacing()));

        if (rPx >= 1) {
            glLineWidth(kFitLineWidth);
            drawCircle(cx, cy, rPx, kRedR, kRedG, kRedB);
            glLineWidth(kDefaultLineWidth);
        }
    }

    if (_hasEllipseFit && _ellipseFit.valid) {
        drawFittedEllipse(_ellipseFit);
    }

    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN) {
        return;
    }

    _grid.updateCanvasSize(static_cast<int>(_width), static_cast<int>(_height));
    const int nearestIndex = _grid.findNearestPoint(x, y);
    if (nearestIndex >= 0) {
        _grid.toggleSelected(nearestIndex);
        refresh();
    }
}

void MyCanvas::onKeyboard(unsigned char key, int x, int y)
{
    (void)x;
    (void)y;

    switch (key) {
    case 'g':
    case 'G': {
        const std::vector<GeometryUtils::Point2D> selected = _grid.getSelectedGridPoints();
        _circleFit = CircleFitter::fit(selected);
        _hasCircleFit = _circleFit.valid;
        _hasEllipseFit = false;

        if (_circleFit.valid) {
            std::cout << "Best-fit circle: center=(" << _circleFit.center.x << ", "
                      << _circleFit.center.y << "), radius=" << _circleFit.radius << std::endl;
        } else {
            std::cout << "Circle fit failed: " << _circleFit.errorMessage << std::endl;
        }
        refresh();
        break;
    }
    case 'e':
    case 'E': {
        const std::vector<GeometryUtils::Point2D> selected = _grid.getSelectedGridPoints();
        _ellipseFit = EllipseFitter::fit(selected);
        _hasEllipseFit = _ellipseFit.valid;
        _hasCircleFit = false;

        if (_ellipseFit.valid) {
            const double angleDeg = _ellipseFit.angleRadians * 180.0 / std::atan2(0.0, -1.0);
            std::cout << "Best-fit ellipse: center=(" << _ellipseFit.center.x << ", "
                      << _ellipseFit.center.y << "), a=" << _ellipseFit.semiMajor
                      << ", b=" << _ellipseFit.semiMinor << ", angle=" << angleDeg << " deg"
                      << std::endl;
        } else {
            std::cout << "Ellipse fit failed: " << _ellipseFit.errorMessage << std::endl;
        }
        refresh();
        break;
    }
    case 'c':
    case 'C':
        _grid.clearSelection();
        _hasCircleFit = false;
        _hasEllipseFit = false;
        _circleFit = CircleFitResult{};
        _ellipseFit = EllipseFitResult{};
        std::cout << "Grid cleared." << std::endl;
        refresh();
        break;
    case 27: // ESC
        exit(0);
        break;
    default:
        break;
    }
}
