#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"
#include "CircleFitter.h"
#include "EllipseFitter.h"
#include "GridModel.h"

//! Custom canvas for Problem 2: interactive point selection, best-fit circle, and best-fit ellipse.
class MyCanvas : public Canvas
{
public:
    MyCanvas();
    virtual ~MyCanvas();

    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;

private:
    void drawGrid();
    void drawFittedEllipse(const EllipseFitResult& ellipse);

    GridModel _grid;
    CircleFitResult _circleFit;
    EllipseFitResult _ellipseFit;
    bool _hasCircleFit;
    bool _hasEllipseFit;
};

#endif // MyCanvas_h
