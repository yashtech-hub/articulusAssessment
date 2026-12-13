#include "MyCanvas.h"
#include <iostream>

int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    MyCanvas* canvas = new MyCanvas();
    canvas->create(600, 600, "Problem 1 - Circle Rasterization");

    std::cout << "Problem 1: Circle Rasterization\n"
              << "  - Left-click and drag to draw a circle.\n"
              << "  - Release to highlight nearest grid points and show inner/outer circles.\n"
              << "  - Click and drag again to reset and draw a new circle.\n"
              << "  - Press ESC to exit.\n";

    glutMainLoop();
    return 0;
}
