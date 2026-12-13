#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"
#include "CircleRasterizer.h"
#include "GridModel.h"

//! Custom canvas for Problem 1: interactive click-and-drag circle rasterization.
class MyCanvas : public Canvas
{
public:
    MyCanvas();
    virtual ~MyCanvas();

    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMotion(int x, int y) override;

private:
    void resetState();
    void drawGrid();

    GridModel _grid;
    GeometryUtils::Point2D _centerGrid;
    double _radiusGrid;
    bool _isDragging;
    bool _hasCircle;
    RasterizeResult _rasterResult;
};

#endif // MyCanvas_h
