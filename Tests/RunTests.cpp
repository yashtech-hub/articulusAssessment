#include "GeometryUtils.h"
#include "GridModel.h"
#include "CircleRasterizer.h"
#include "CircleFitter.h"
#include "EllipseFitter.h"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <vector>

namespace
{
    constexpr double kPi = 3.14159265358979323846;

    void check(bool condition, const char* expr, int line)
    {
        if (!condition) {
            std::cerr << "[FAIL] Line " << line << ": " << expr << std::endl;
            std::exit(1);
        }
    }

#define TEST_CHECK(cond) check((cond), #cond, __LINE__)

    bool approxEqual(double a, double b, double tol = 1e-4)
    {
        return std::abs(a - b) <= tol;
    }

    void testGridModel()
    {
        GridModel grid;
        TEST_CHECK(grid.getPointCount() == 400);
        for (int i = 0; i < grid.getPointCount(); ++i) {
            TEST_CHECK(!grid.getPoint(i).selected);
        }

        grid.updateCanvasSize(600, 600);
        const GeometryUtils::Point2D p = grid.gridToCanvas(4.35, 7.82);
        const GeometryUtils::Point2D back = grid.canvasToGrid(p.x, p.y);
        TEST_CHECK(approxEqual(back.x, 4.35, 1e-6));
        TEST_CHECK(approxEqual(back.y, 7.82, 1e-6));

        const GeometryUtils::Point2D p00 = grid.gridToCanvas(0.0, 0.0);
        const int hit00 = grid.findNearestPoint(static_cast<int>(std::lround(p00.x + 2.0)),
                                                static_cast<int>(std::lround(p00.y - 2.0)));
        TEST_CHECK(hit00 == 0);

        const int farMiss = grid.findNearestPoint(2, 2);
        TEST_CHECK(farMiss == -1);

        grid.toggleSelected(hit00);
        TEST_CHECK(grid.getPoint(0).selected);
        grid.toggleSelected(hit00);
        TEST_CHECK(!grid.getPoint(0).selected);

        grid.setSelected(15, true);
        grid.clearSelection();
        TEST_CHECK(grid.getSelectedGridPoints().empty());
        std::cout << "[PASS] GridModel tests\n";
    }

    void testCircleRasterizer()
    {
        GridModel grid;

        // Off-grid center and medium radius
        const GeometryUtils::Point2D center{ 9.37, 9.64 };
        const double radius = 5.2;
        const RasterizeResult res = CircleRasterizer::rasterize(grid, center, radius);
        TEST_CHECK(res.hasSelection);
        TEST_CHECK(res.selectedIndices.size() >= 20 && res.selectedIndices.size() <= 45);
        TEST_CHECK(res.innerRadiusGrid <= radius);
        TEST_CHECK(res.outerRadiusGrid >= radius);
        TEST_CHECK(res.outerRadiusGrid - res.innerRadiusGrid <= 1.5);

        // Small circle
        const RasterizeResult smallRes = CircleRasterizer::rasterize(grid, { 10.2, 10.4 }, 1.5);
        TEST_CHECK(smallRes.hasSelection);

        // Near canvas boundary
        const RasterizeResult edgeRes = CircleRasterizer::rasterize(grid, { 1.2, 1.4 }, 2.0);
        TEST_CHECK(edgeRes.hasSelection);

        // Zero radius & tiny radius inside cell (empty selection)
        const RasterizeResult zeroRes = CircleRasterizer::rasterize(grid, { 9.5, 9.5 }, 0.0);
        TEST_CHECK(!zeroRes.hasSelection);
        const RasterizeResult tinyRes = CircleRasterizer::rasterize(grid, { 9.5, 9.5 }, 0.2);
        TEST_CHECK(!tinyRes.hasSelection);

        // Circle outside grid
        const RasterizeResult outRes = CircleRasterizer::rasterize(grid, { -10.0, -10.0 }, 2.0);
        TEST_CHECK(!outRes.hasSelection);

        std::cout << "[PASS] CircleRasterizer tests\n";
    }

    void testCircleFitter()
    {
        // Insufficient points
        TEST_CHECK(!CircleFitter::fit({}).valid);
        TEST_CHECK(!CircleFitter::fit({ { 1.0, 2.0 } }).valid);
        TEST_CHECK(!CircleFitter::fit({ { 1.0, 2.0 }, { 4.0, 5.0 } }).valid);

        // Collinear points
        TEST_CHECK(!CircleFitter::fit({ { 0.0, 5.0 }, { 5.0, 5.0 }, { 12.0, 5.0 } }).valid);
        TEST_CHECK(!CircleFitter::fit({ { 2.0, 2.0 }, { 6.0, 6.0 }, { 14.0, 14.0 } }).valid);

        // Repeated points (fewer than 3 unique)
        TEST_CHECK(!CircleFitter::fit({ { 3.0, 3.0 }, { 3.0, 3.0 }, { 7.0, 8.0 }, { 7.0, 8.0 } }).valid);

        // Valid points on a known circle
        std::vector<GeometryUtils::Point2D> pts;
        for (int i = 0; i < 12; ++i) {
            const double angle = (2.0 * kPi * i) / 12.0;
            pts.push_back({ 9.5 + 5.25 * std::cos(angle), 10.25 + 5.25 * std::sin(angle) });
        }
        const CircleFitResult fit = CircleFitter::fit(pts);
        TEST_CHECK(fit.valid);
        TEST_CHECK(approxEqual(fit.center.x, 9.5, 1e-5));
        TEST_CHECK(approxEqual(fit.center.y, 10.25, 1e-5));
        TEST_CHECK(approxEqual(fit.radius, 5.25, 1e-5));

        std::cout << "[PASS] CircleFitter tests\n";
    }

    void verifyEllipseCase(double cx, double cy, double a, double b, double angleDeg)
    {
        const double angleRad = angleDeg * kPi / 180.0;
        const double cosA = std::cos(angleRad);
        const double sinA = std::sin(angleRad);

        std::vector<GeometryUtils::Point2D> pts;
        for (int i = 0; i < 16; ++i) {
            const double t = (2.0 * kPi * i) / 16.0;
            const double lx = a * std::cos(t);
            const double ly = b * std::sin(t);
            pts.push_back({
                cx + lx * cosA - ly * sinA,
                cy + lx * sinA + ly * cosA
            });
        }

        const EllipseFitResult res = EllipseFitter::fit(pts);
        TEST_CHECK(res.valid);
        TEST_CHECK(approxEqual(res.center.x, cx, 1e-4));
        TEST_CHECK(approxEqual(res.center.y, cy, 1e-4));
        TEST_CHECK(approxEqual(res.semiMajor, a, 1e-4));
        TEST_CHECK(approxEqual(res.semiMinor, b, 1e-4));

        if (std::abs(a - b) > 0.1) {
            double diff = std::fmod(std::abs(res.angleRadians - angleRad), kPi);
            if (diff > kPi * 0.5) {
                diff = kPi - diff;
            }
            TEST_CHECK(diff < 1e-4);
        }
    }

    void testEllipseFitter()
    {
        // Insufficient & collinear
        TEST_CHECK(!EllipseFitter::fit({ { 0, 0 }, { 1, 1 }, { 2, 0 }, { 1, -1 } }).valid);
        TEST_CHECK(!EllipseFitter::fit({ { 0, 0 }, { 1, 1 }, { 2, 2 }, { 3, 3 }, { 4, 4 } }).valid);

        // Horizontal, vertical, rotated, and nearly circular ellipses
        verifyEllipseCase(10.0, 10.0, 6.0, 3.0, 0.0);
        verifyEllipseCase(9.5, 10.5, 6.5, 2.5, 90.0);
        verifyEllipseCase(10.0, 9.0, 6.0, 2.5, 35.0);
        verifyEllipseCase(10.0, 10.0, 5.0, 4.7, 20.0);

        // Hyperbolic points should be rejected cleanly as non-ellipse
        const std::vector<GeometryUtils::Point2D> hyperbola = {
            { -4.0,  3.87298 }, { -3.0,  2.82843 }, { -2.0,  1.73205 },
            {  2.0, -1.73205 }, {  3.0, -2.82843 }, {  4.0, -3.87298 }
        };
        TEST_CHECK(!EllipseFitter::fit(hyperbola).valid);

        std::cout << "[PASS] EllipseFitter tests\n";
    }
}

int main()
{
    testGridModel();
    testCircleRasterizer();
    testCircleFitter();
    testEllipseFitter();
    std::cout << "All tests passed successfully!\n";
    return 0;
}
