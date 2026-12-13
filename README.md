# Articulus Software Engineer (C++) Assignment

Interactive 2D geometry applications built in C++ with OpenGL/GLUT on a 20 × 20 point grid:

1. **Problem 1 – Circle Rasterization** (`Problem1_CircleRasterization/`): Click and drag to define an arbitrary circle, highlight nearest-neighbor grid points on the circumference, and draw the original, inner, and outer bounding circles.
2. **Problem 2 – Best-Fit Circle & Extra Credit Best-Fit Ellipse** (`Problem2_BestFitCircle/`): Click grid points to toggle selection, press `G` to compute the algebraic least-squares best-fit circle, press `E` (Extra Credit) for the best-fit rotated ellipse, or press `C` to reset.

---

## Project Structure

```text
articulus-cpp-assignment/
├── ArticulusAssignment.sln              # Combined Visual Studio solution (Problem1, Problem2, Tests)
├── Common/                              # Shared framework and geometry modules
│   ├── Canvas.h / Canvas.cpp            # GLUT window, rendering, mouse, drag motion & keyboard callbacks
│   ├── GridModel.h / GridModel.cpp      # 20x20 grid state & logical/canvas coordinate mapping
│   ├── GeometryUtils.h / GeometryUtils.cpp  # Point2D, distance helpers, Gaussian elimination
│   ├── glut.h
│   ├── glut32.lib
│   └── glut32.dll
├── Problem1_CircleRasterization/
│   ├── Problem1.sln / Problem1.vcxproj
│   ├── main.cpp
│   ├── MyCanvas.h / MyCanvas.cpp
│   └── CircleRasterizer.h / CircleRasterizer.cpp
├── Problem2_BestFitCircle/
│   ├── Problem2.sln / Problem2.vcxproj
│   ├── main.cpp
│   ├── MyCanvas.h / MyCanvas.cpp
│   ├── CircleFitter.h / CircleFitter.cpp
│   └── EllipseFitter.h / EllipseFitter.cpp
├── Tests/
│   ├── Tests.vcxproj
│   └── RunTests.cpp                     # Unit & edge-case tests for all geometry modules
└── Documentation/
    ├── Algorithm_Explanation.md
    ├── Testing_Report.md
    └── Screenshots/
```

---

## Environment & Dependencies

- **OS:** Windows (Win32 target matching `glut32.lib` / `glut32.dll`)
- **Compiler / IDE:** Visual Studio 2026 Build Tools (`v145` toolset, `/W4` warning level); compatible with Visual Studio 2019/2022/2026 (retarget solution in IDE if using an older/newer toolset such as `v143` or `v120`).
- **Dependencies:** Standard OpenGL / GLU (`opengl32.lib`, `glu32.lib`) and GLUT (`glut.h`, `glut32.lib`, `glut32.dll` bundled in `Common/`). No third-party libraries are used.

---

## Build Instructions

### Option A: Visual Studio IDE
1. Open `ArticulusAssignment.sln` (or open `Problem1_CircleRasterization/Problem1.sln` / `Problem2_BestFitCircle/Problem2.sln` individually).
2. If prompted on an older/newer Visual Studio version, select **Retarget solution** to your installed Windows SDK and Platform Toolset.
3. Select **Release | Win32** (or **Debug | Win32**) and build (`Ctrl+Shift+B`).
   - A post-build step automatically copies `Common/glut32.dll` into the output folder.

### Option B: Visual Studio Code
1. Open the `articulus-cpp-assignment` folder in VS Code (`code .`).
2. Press `Ctrl+Shift+B` to run **Build All (Release Win32)**.
3. Open the Command Palette (`Ctrl+Shift+P`) → **Tasks: Run Task** to run:
   - **Run Problem 1 (Circle Rasterization)**
   - **Run Problem 2 (Best-Fit Circle & Ellipse)**
   - **Run Unit Tests**
4. Or press `F5` (Run & Debug) to launch `Problem1.exe`, `Problem2.exe`, or `Tests.exe` with the Visual Studio Windows Debugger (`cppvsdbg`).

### Option C: Command Line (MSBuild)
From a PowerShell or Developer Command Prompt:

```powershell
msbuild ArticulusAssignment.sln /p:Configuration=Release /p:Platform=Win32 /v:minimal
```

*(If using VS 2022 `v143`, append `/p:PlatformToolset=v143`.)*

---

## Run Instructions & Controls

After building the combined solution, executables are located in `Release/` (or `Debug/`).

### Problem 1 – Circle Rasterization
Run `Release\Problem1.exe`:
- **Left-click + Drag:** Set the exact circle center (not snapped to grid points) and preview the circle radius dynamically.
- **Release Left Mouse Button:** Rasterize the circumference onto the 20 × 20 grid:
  - **Blue points:** Nearest-neighbor grid points representing the circle.
  - **Thick blue circle:** Original user-specified circle.
  - **Thin red circles:** Inner (`r_min`) and outer (`r_max`) circles enclosing the highlighted points.
- **Left-click + Drag again:** Resets the grid and previous circles and starts a new circle.
- **ESC:** Exit.

### Problem 2 – Best-Fit Circle & Extra Credit Best-Fit Ellipse
Run `Release\Problem2.exe`:
- **Left-click a grid point:** Toggle selection between gray (unselected) and blue (selected).
- **Press `G`:** Compute and display the best-fit circle (red) using least-squares fitting.
- **Press `E`:** Compute and display the best-fit ellipse (green, Extra Credit).
- **Press `C`:** Clear all selected points and remove any fitted circle/ellipse.
- **ESC:** Exit.

### Running Unit Tests
```powershell
.\Release\Tests.exe
```

---

## Algorithms Summary

- **Circle Rasterization:** Evaluates dominant-axis scanline/column crossings in continuous logical grid space (`O(400)` per circle) to select a thin, gap-free set of nearest-neighbor circumference points without snapping the center.
- **Best-Fit Circle:** Centroid-centered algebraic least-squares (Kåsa method) solving a 3 × 3 normal system via Gaussian elimination with partial pivoting, with checks for `< 3` points, duplicates, and collinearity.
- **Best-Fit Ellipse (Extra Credit):** Trace-normalized (`A + C = 1`) 5 × 5 algebraic least-squares conic fit, validating `4AC - B^2 > 0` before extracting center, semi-axes, and rotation angle.

See [Documentation/Algorithm_Explanation.md](Documentation/Algorithm_Explanation.md) for mathematical derivations and [Documentation/Testing_Report.md](Documentation/Testing_Report.md) for verification results.

---

## Known Limitations

- Algebraic least-squares circle/ellipse fitting is fast and closed-form (`O(n)`), though for severely partial arcs with heavy noise, geometric (orthogonal-distance) iterative fitting would minimize Euclidean error further.
- Build targets `Win32` (32-bit) to match the provided `glut32.lib` and `glut32.dll`.
