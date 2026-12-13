# Articulus Software Engineer (C++) Assignment

**Author:** Yashwanth Chigullapally (`yashtech-hub`)

Interactive 2D geometry applications written in C++ with OpenGL/GLUT on a 20 × 20 point grid, with no external third-party libraries:

- **Problem 1 – Circle Rasterization** (`Problem1_CircleRasterization/`): Click and drag to draw a circle from an exact off-grid center, highlight the nearest grid points representing its circumference, and render the original, inner, and outer bounding circles.
- **Problem 2 – Best-Fit Circle & Extra Credit Ellipse** (`Problem2_BestFitCircle/`): Click grid points to toggle them blue/gray, press `G` to compute the algebraic least-squares best-fit circle, press `E` (Extra Credit) for the best-fit rotated ellipse, or press `C` to reset.

---

## Visual Preview

| Initial 20 × 20 Grid | Problem 1: Circle Rasterization | Problem 2: Best-Fit Circle (`G`) | Extra Credit: Best-Fit Ellipse (`E`) |
| :---: | :---: | :---: | :---: |
| ![Initial Grid](Documentation/Screenshots/01_Initial_Grid.png) | ![Circle Rasterization](Documentation/Screenshots/02_Circle_Rasterization.png) | ![Best-Fit Circle](Documentation/Screenshots/04_Best_Fit_Circle.png) | ![Best-Fit Ellipse](Documentation/Screenshots/05_Best_Fit_Ellipse.png) |

---

## Folder Structure

```text
articulus_Assessment-/
├── ArticulusAssignment.sln                  # Solution containing Problem1, Problem2, and Tests
├── .vscode/                                 # VS Code build, run, debug, and IntelliSense setup
├── Common/                                  # Shared framework and math/grid modules
│   ├── Canvas.h / Canvas.cpp                # GLUT wrapper + added mouse drag motion callback
│   ├── GridModel.h / GridModel.cpp          # 20x20 grid state and logical <-> pixel mapping
│   ├── GeometryUtils.h / GeometryUtils.cpp  # Point2D, Euclidean distance, Gaussian elimination
│   ├── glut.h
│   ├── glut32.lib
│   └── glut32.dll
├── Problem1_CircleRasterization/            # Standalone Problem 1 application
│   ├── Problem1.sln / Problem1.vcxproj
│   ├── main.cpp
│   ├── MyCanvas.h / MyCanvas.cpp
│   └── CircleRasterizer.h / CircleRasterizer.cpp
├── Problem2_BestFitCircle/                  # Standalone Problem 2 + Extra Credit application
│   ├── Problem2.sln / Problem2.vcxproj
│   ├── main.cpp
│   ├── MyCanvas.h / MyCanvas.cpp
│   ├── CircleFitter.h / CircleFitter.cpp
│   └── EllipseFitter.h / EllipseFitter.cpp
├── Tests/
│   ├── Tests.vcxproj
│   └── RunTests.cpp                         # Unit & edge-case tests for all geometry modules
└── Documentation/
    ├── Algorithm_Explanation.md             # Design notes and mathematical derivations
    ├── Testing_Report.md                    # Unit test & interactive verification results
    └── Screenshots/                         # Captured OpenGL screenshots
```

---

## Environment & Dependencies

- **OS:** Windows (Win32 target matching the supplied `glut32.lib` and `glut32.dll`)
- **Compiler / IDE:** MSVC (`v145` toolset, `/W4`); compatible with Visual Studio 2019/2022/2026 (retarget the solution if using a different toolset such as `v143` or `v120`)
- **Dependencies:** Standard Windows OpenGL / GLU (`opengl32.lib`, `glu32.lib`) and the bundled GLUT files in `Common/`

---

## Build & Run

### Option 1: Visual Studio Code
1. Open the repository folder in VS Code (`code .`).
2. Press `Ctrl+Shift+B` to run **Build All (Release Win32)**.
3. Open **Tasks: Run Task** (`Ctrl+Shift+P`) to run **Problem 1**, **Problem 2**, or **Unit Tests**, or press `F5` to debug.

### Option 2: Visual Studio IDE
1. Open `ArticulusAssignment.sln` (or open `Problem1.sln` / `Problem2.sln` individually).
2. If prompted, choose **Retarget solution** for your installed Windows SDK and Platform Toolset.
3. Select **Release | Win32** (or **Debug | Win32**) and build (`Ctrl+Shift+B`). A post-build step copies `Common/glut32.dll` next to the `.exe`.

### Option 3: Command Line (MSBuild)
```powershell
msbuild ArticulusAssignment.sln /p:Configuration=Release /p:Platform=Win32 /v:minimal
.\Release\Tests.exe
```

---

## Controls

### Problem 1 (`Problem1.exe`)
- **Left-click + Drag:** Anchor the exact circle center (not snapped to grid points) and preview radius while dragging.
- **Release Mouse Button:** Highlight nearest-neighbor circumference points in blue, draw the original circle in thick blue, and draw the inner/outer bounding circles in thin red.
- **Click + Drag Again:** Resets the grid and starts a new circle.
- **`ESC`:** Exit.

### Problem 2 & Extra Credit (`Problem2.exe`)
- **Left-click a grid point:** Toggle selection between gray and blue.
- **`G`:** Fit and draw the best-fit circle (red) from selected points.
- **`E`:** Fit and draw the best-fit rotated ellipse (green, Extra Credit).
- **`C`:** Reset all grid points to gray and clear fitted shapes.
- **`ESC`:** Exit.

---

## Algorithm Overview

- **Circle Rasterization:** Checks dominant-axis scanline/column crossings in continuous logical grid space (`O(400)`) so arbitrary off-grid centers produce a thin, gap-free circumference without thick clusters.
- **Best-Fit Circle:** Centroid-centered algebraic least squares (Kåsa method) solving a 3 × 3 normal system via Gaussian elimination with partial pivoting, rejecting `< 3` unique points and collinear sets.
- **Best-Fit Ellipse (Extra Credit):** Trace-normalized (`A + C = 1`) 5 × 5 least-squares conic fit validating `4AC - B^2 > 0` to reject hyperbolas/parabolas before extracting center, semi-axes, and rotation angle.

Detailed math and test results are in [Documentation/Algorithm_Explanation.md](Documentation/Algorithm_Explanation.md) and [Documentation/Testing_Report.md](Documentation/Testing_Report.md).

---

## Known Limitations

- Closed-form algebraic least squares (`O(n)`) is fast and exact for full/clean point sets; for tiny noisy arcs, iterative geometric distance fitting would refine Euclidean residuals further.
- Build targets `Win32` to link against the provided 32-bit `glut32.lib` and `glut32.dll`.
