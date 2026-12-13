#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"
#include "CircleFitter.h"
#include "GridModel.h"

//! Custom canvas for Problem 2: interactive point selection and best-fit circle.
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

    GridModel _grid;
    CircleFitResult _circleFit;
    bool _hasCircleFit;
};

#endif // MyCanvas_h
