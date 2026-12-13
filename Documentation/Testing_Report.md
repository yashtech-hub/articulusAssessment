# Testing Report

## 1. Automated Unit & Edge-Case Tests (`Tests/RunTests.cpp`)

Built with Visual Studio 2026 Build Tools (`v145`, Win32, `/W4`) in both `Debug` and `Release` configurations with 0 errors and 0 warnings, and executed via `Debug\Tests.exe` and `Release\Tests.exe`:

| Suite | Cases Verified | Status |
| :--- | :--- | :--- |
| `GridModel` | 400 initial unselected points, `gridToCanvas`/`canvasToGrid` round-trip without snapping, `findNearestPoint` hit & far-click rejection, `toggleSelected`, `clearSelection` | **Pass** |
| `CircleRasterizer` | Off-grid center `(9.37, 9.64)` with `r = 5.2`, `innerRadius <= r <= outerRadius`, small circle (`r = 1.5`), boundary circle (`(1.2, 1.4)`), zero-radius, tiny sub-cell radius (`r = 0.2`), out-of-grid circle | **Pass** |
| `CircleFitter` | 0 / 1 / 2 points rejected, horizontal & diagonal collinear points rejected, duplicate points rejected, exact 12-point circle (`(9.5, 10.25)`, `r = 5.25`) recovered within `1e-5` | **Pass** |
| `EllipseFitter` | Fewer than 5 points rejected, collinear points rejected, horizontal (`0°`), vertical (`90°`), rotated (`35°`), nearly circular (`a=5.0, b=4.7`) ellipses recovered within `1e-4`, hyperbolic points rejected cleanly | **Pass** |

---

## 2. Interactive Application Verification

| Test | Expected Result | Actual Result | Status |
| :--- | :--- | :--- | :--- |
| Application startup (Problem 1 & 2) | Centered 20 × 20 grid of 400 gray points appears | 400 evenly spaced gray points rendered on 600 × 600 white canvas (`01_Initial_Grid.png`) | **Pass** |
| Circle drag & preview (Problem 1) | Mouse-down captures exact off-grid center; drag updates preview radius | `onMouseMotion` updates radius continuously (`r = sqrt(dx^2 + dy^2)`) | **Pass** |
| Circle rasterization (Problem 1) | Blue circumference points, thick blue original circle, thin red inner/outer circles | Center `(9.19841, 9.19841)`, `r = 5.0596`, 29 blue points, `r_inner = 4.72239`, `r_outer = 5.50175` (`02_Circle_Rasterization.png`) | **Pass** |
| Problem 1 reset | New left-click & drag clears previous points and circles | `resetState()` restores all 400 points to gray and clears previous result | **Pass** |
| Point selection (Problem 2) | Clicking grid point toggles gray ↔ blue; far clicks ignored | 11 points toggled blue (`03_Selected_Points.png`) | **Pass** |
| Best-fit circle (`G` key) | Least-squares circle displayed in red over selected points | Fitted circle `center=(9.67064, 9.8486)`, `radius=5.13335` rendered (`04_Best_Fit_Circle.png`) | **Pass** |
| Best-fit ellipse (`E` key, Extra Credit) | Rotated ellipse displayed in green over selected points | Fitted ellipse `center=(9.67811, 9.80591)`, `a=5.66195`, `b=4.53793`, `angle=-9.96306°` rendered (`05_Best_Fit_Ellipse.png`) | **Pass** |
| Clear command (`C` key) | All points reset to gray and fitted shape removed | `clearSelection()` and state reset executed cleanly | **Pass** |
| Invalid input handling | `< 3` points (circle), `< 5` points (ellipse), collinear/hyperbolic sets handled safely | Returns `valid = false` with descriptive console error message; no crash or `NaN` | **Pass** |

---

## 3. Screenshots

### Initial 20 × 20 Grid
![Initial Grid](Screenshots/01_Initial_Grid.png)

### Problem 1 – Circle Rasterization
![Circle Rasterization](Screenshots/02_Circle_Rasterization.png)

### Problem 2 – Selected Grid Points
![Selected Points](Screenshots/03_Selected_Points.png)

### Problem 2 – Best-Fit Circle
![Best-Fit Circle](Screenshots/04_Best_Fit_Circle.png)

### Extra Credit – Best-Fit Ellipse
![Best-Fit Ellipse](Screenshots/05_Best_Fit_Ellipse.png)
