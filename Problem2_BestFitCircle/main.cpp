#include "MyCanvas.h"
#include <iostream>

int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    MyCanvas* canvas = new MyCanvas();
    canvas->create(600, 600, "Problem 2 - Best-Fit Circle");

    std::cout << "Problem 2: Best-Fit Circle (and Extra Credit Best-Fit Ellipse)\n"
              << "  - Left-click grid points to toggle them blue/gray.\n"
              << "  - Press G to generate the best-fit circle.\n"
              << "  - Press E to generate the best-fit ellipse (Extra Credit).\n"
              << "  - Press C to clear the grid.\n"
              << "  - Press ESC to exit.\n";

    glutMainLoop();
    return 0;
}
