# Algorithm & Design Explanation

## 1. Architecture Overview

The solution separates window/input plumbing, shared grid & math utilities, and problem-specific algorithms into clean modules without external third-party libraries:

- **`Common/`**
  - `Canvas.h / Canvas.cpp`: Starter GLUT wrapper extended with `onMouseMotion(int x, int y)` and `glutMotionFunc` registration to support live mouse dragging.
  - `GeometryUtils.h / GeometryUtils.cpp`: `Point2D`, Euclidean distance helpers, and Gaussian elimination with partial pivoting (`solveLinearSystem`).
  - `GridModel.h / GridModel.cpp`: Manages the 20 × 20 grid (400 points) in logical grid space `[0, 19] × [0, 19]` separately from canvas pixel coordinates.
- **`Problem1_CircleRasterization/`**
  - `CircleRasterizer.h / CircleRasterizer.cpp`: Selects nearest-neighbor circumference grid points and computes inner/outer bounding radii.
  - `MyCanvas.h / MyCanvas.cpp`: Handles mouse-down, drag preview, mouse-up rasterization, and reset-on-new-drag.
- **`Problem2_BestFitCircle/`**
  - `CircleFitter.h / CircleFitter.cpp`: Algebraic least-squares circle fitter (3 × 3 normal system).
  - `EllipseFitter.h / EllipseFitter.cpp`: Extra-credit trace-normalized least-squares ellipse fitter (5 × 5 normal system).
  - `MyCanvas.h / MyCanvas.cpp`: Handles click-to-toggle point selection and `G` / `E` / `C` keyboard controls.

---

## 2. Shared 20 × 20 Grid & Coordinate Separation

- Each grid point has logical coordinates `(col, row)` with `col, row ∈ {0, 1, ..., 19}` and a boolean `selected` flag.
- On window creation or resize, `GridModel::updateCanvasSize(width, height)` computes a uniform square spacing `s` centered in the window with an 8% margin (minimum 24 px):
  - `gridToCanvas(gx, gy) = (originX + gx * s, originY + gy * s)`
  - `canvasToGrid(px, py) = ((px - originX) / s, (py - originY) / s)`
- Using uniform X/Y spacing ensures circles in pixel space remain circles in logical grid space, even if the window is resized to a non-square aspect ratio.
- `canvasToGrid` preserves exact floating-point coordinates without snapping to integer grid positions.
- Point picking (`findNearestPoint`) performs an `O(400)` scan and accepts clicks within `0.45 * spacing` of the nearest grid point.

---

## 3. Problem 1 – Circle Rasterization

### 3.1 Mouse Drag & Center Preservation
1. **Left button down**: Resets previous selection and circles, then converts the exact mouse-down pixel position to continuous grid coordinates `centerGrid = canvasToGrid(x, y)` (no grid snapping).
2. **Mouse motion**: Computes `radiusGrid = distance(centerGrid, canvasToGrid(x, y))` and draws a thin preview circle.
3. **Left button up**: Finalizes `radiusGrid`, hides the preview, runs `CircleRasterizer::rasterize`, highlights selected points in blue, and renders the original, inner, and outer circles.

### 3.2 Nearest-Neighbor Rasterization Rule
For each grid point `(col, row)` with offsets `dx = col - cx`, `dy = row - cy`:
- **Horizontal-dominant region (`|dx| >= |dy|`)**: When `|dy| <= r`, the ideal circle crosses row `row` at horizontal offset `dx_ideal = sqrt(r^2 - dy^2)`. The grid point is selected if `||dx| - dx_ideal| <= 0.5`.
- **Vertical-dominant region (`|dy| > |dx|`)**: When `|dx| <= r`, the ideal circle crosses column `col` at vertical offset `dy_ideal = sqrt(r^2 - dx^2)`. The grid point is selected if `||dy| - dy_ideal| <= 0.5`.

**Why this rule?**
A naive constant radial-error band `|d - r| <= tau` either leaves gaps near 45° diagonals (when `tau < 0.5`) or creates thick double-point clusters along the axes (when `tau >= 0.5`). Checking the crossing offset along the dominant coordinate axis picks the single closest grid point per scanline/column in every octant, works for arbitrary non-integer centers `(cx, cy)`, and runs in `O(400)` time.

### 3.3 Inner and Outer Circles
Given the highlighted point set `{P_1, ..., P_k}` with Euclidean distances `d_i = ||P_i - centerGrid||`:
- `r_inner = min(d_1, ..., d_k)`
- `r_outer = max(d_1, ..., d_k)`

Both bounding circles share the user's exact `centerGrid` and are drawn in thin red (`glLineWidth(1.2f)`), while the original circle is drawn in thick blue (`glLineWidth(3.0f)`). Empty selections and zero-radius clicks are handled safely without drawing degenerate circles.

---

## 4. Problem 2 – Best-Fit Circle

### 4.1 Algebraic Least Squares (Kåsa Method)
Starting from `(x - a)^2 + (y - b)^2 = r^2`, expanding yields:
`x^2 + y^2 + A*x + B*y + C = 0`
where `a = -A / 2`, `b = -B / 2`, and `r = sqrt(a^2 + b^2 - C)`.

To keep the 3 × 3 normal matrix well-conditioned, points are first translated by their centroid `(meanX, meanY)`:
`u_i = x_i - meanX`, `v_i = y_i - meanY`, `w_i = u_i^2 + v_i^2`.

Minimizing `sum (u_i^2 + v_i^2 + A*u_i + B*v_i + C)^2` gives the 3 × 3 symmetric normal system:
```
[ sum(u^2)  sum(u*v)  sum(u) ] [ A ]   [ -sum(u*w) ]
[ sum(u*v)  sum(v^2)  sum(v) ] [ B ] = [ -sum(v*w) ]
[ sum(u)    sum(v)    n      ] [ C ]   [ -sum(w)   ]
```
This system is solved in `O(n)` accumulation + `O(1)` solve time using Gaussian elimination with partial pivoting (`GeometryUtils::solveLinearSystem`).

### 4.2 Edge-Case & Invalid Input Handling
- **Fewer than 3 unique points** (including 0, 1, 2 points, or repeated duplicates): Rejected cleanly with a console message.
- **Collinear or nearly collinear points**: Detected via partial-pivoting singularity check (`|pivot| < 1e-9`) and radius stability check (`radius <= 1000 * maxCenteredDist`), preventing division by zero, `NaN`, or `Inf`.
- **Non-positive `r^2` or non-finite values**: Explicitly checked before returning `valid = true`.

---

## 5. Extra Credit – Best-Fit Ellipse

A general conic in centroid-centered coordinates `(u, v)` is:
`A*u^2 + B*u*v + C*v^2 + D*u + E*v + F = 0`.

Imposing the rotation-invariant trace normalization `A + C = 1` (`C = 1 - A`) eliminates the trivial zero solution and avoids singularities if the ellipse passes near the centroid:
`A*(u^2 - v^2) + B*(u*v) + D*u + E*v + F = -v^2`.

This forms a 5 × 5 linear least-squares normal system solved via `GeometryUtils::solveLinearSystem`. After solving:
1. Verify the ellipse discriminant `4*A*C - B^2 > 1e-7` (rejects hyperbolas and parabolas).
2. Recover the center `(uc, vc)` from the gradient-zero equations:
   - `uc = (B*E - 2*C*D) / (4*A*C - B^2)`
   - `vc = (B*D - 2*A*E) / (4*A*C - B^2)`
3. Evaluate `k = -(A*uc^2 + B*uc*vc + C*vc^2 + D*uc + E*vc + F)` and require `k > 0`.
4. Compute eigenvalues `lambda_min`, `lambda_max` of `[[A, B/2], [B/2, C]]`:
   - `semiMajor = sqrt(k / lambda_min)`
   - `semiMinor = sqrt(k / lambda_max)`
   - `angleRadians = 0.5 * atan2(-B, C - A)`
5. Render the rotated ellipse in OpenGL using a 96-segment `GL_LINE_LOOP`.
