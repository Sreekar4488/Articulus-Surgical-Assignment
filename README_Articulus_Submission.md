# Articulus Surgical – C++ Coding Assignment

This submission contains two separate Visual Studio C++ projects for the Articulus assignment.

## Folder structure

Keep the files arranged as follows:

```text
Articulus_Submission/
├── Problem 1 - Circle Rasterization/
│   ├── assignment.sln
│   ├── Assignment.vcxproj
│   ├── MyCanvas.cpp
│   ├── MyCanvas.h
│   ├── Canvas.cpp
│   ├── Canvas.h
│   └── other project files
│
├── Problem 2 - Best Fit Circle/
│   ├── assignment.sln
│   ├── Assignment.vcxproj
│   ├── MyCanvas.cpp
│   ├── MyCanvas.h
│   ├── Canvas.cpp
│   ├── Canvas.h
│   └── other project files
│
├── Screenshots/                  (optional: add output screenshots here)
└── README_Articulus_Submission.md
```

The solution and project filenames may retain the names supplied in the starter project. Keep each complete Visual Studio project together in its own folder. Do not submit only the `.sln` file; include its corresponding project files and source files.

## Development environment

- Operating system: Windows 11
- IDE: Microsoft Visual Studio 2019
- Language: C++
- Graphics framework: OpenGL with GLUT
- Configuration used during development: Debug / Win32

## Problem 1 – Circle Rasterization

### Description

The application displays a 20 × 20 grid containing 400 points. The user draws a circle by pressing and dragging the left mouse button.

### Controls

- Hold and drag the left mouse button: set the circle centre at the initial click and update the radius while dragging.
- Release the left mouse button: complete the circle and select grid points used to approximate its circumference.
- Start a new click-and-drag: clear the previous circle and reset the grid-point selection.
- `Esc`: exit the application.

### Implementation overview

- The circle centre is stored at the mouse-down location and is not snapped to a grid point.
- The radius is calculated using Euclidean distance between the centre and the current mouse position.
- Positions are sampled around the ideal circumference at approximately regular intervals.
- For each sample, the algorithm selects the nearest unused grid point, provided it is within the configured distance threshold.
- Selected grid points are displayed in blue; unselected points are gray.
- The original circle is drawn in blue. The inner and outer red circles use the minimum and maximum distances, respectively, from the original centre to the selected grid-point centres.
- The grid is rebuilt when the window dimensions change.

Because the grid contains a finite number of points, the selected points approximate the circumference and may not form a perfectly continuous ring.

## Problem 2 – Best-Fit Circle

### Description

The application displays a 20 × 20 grid containing 400 points. The user selects points and asks the program to calculate a best-fit circle.

### Controls

- Left-click a grid point: toggle it between selected (blue) and unselected (gray).
- `G`: calculate and display the best-fit circle for the selected points.
- `C`: clear the selection and remove the displayed fitted circle.
- `Esc`: exit the application.

### Implementation overview

The program uses algebraic least-squares circle fitting. The circle equation

```text
x² + y² + A·x + B·y + C = 0
```

is formed into a 3 × 3 system of normal equations using the selected points. The system is solved using Gaussian elimination with partial pivoting.

The fitted circle is calculated from the coefficients:

```text
centreX = -A / 2
centreY = -B / 2
radius  = sqrt((A² + B²) / 4 - C)
```

The program checks for fewer than three selected points, a singular or nearly singular system, and an invalid radius before displaying a result. Three or more points are not always sufficient to define a stable circle; for example, collinear or nearly collinear points can make the fit invalid or unstable.

## Build and run

Build each project separately:

1. Open the corresponding `assignment.sln` file in Visual Studio 2019.
2. Select the `Debug` configuration and `Win32` platform, matching the configuration used for development.
3. Select **Build → Rebuild Solution**.
4. Run using **Debug → Start Without Debugging** or press `Ctrl + F5`.

The project requires the OpenGL/GLUT dependencies configured by the supplied Visual Studio project. If building on another computer, make sure the required GLUT headers and libraries are available and that the library architecture matches the selected platform.

## Testing performed

### Problem 1

- Verified that the 20 × 20 grid is displayed.
- Tested drawing small and large circles using mouse click-and-drag.
- Verified that selected grid points are highlighted.
- Verified the original blue circle and inner/outer red circles are displayed.
- Tested starting a new circle and confirmed that the previous circle and selection reset.
- Tested the grid after resizing/maximizing the window.

### Problem 2

- Verified that the 20 × 20 grid is displayed.
- Tested selecting and deselecting points.
- Tested generating a best-fit circle with selected points using `G`.
- Tested resetting the grid using `C`.
- Tested the insufficient-point validation with fewer than three selected points.

## Notes

- Problem 1 and Problem 2 are maintained as separate Visual Studio projects.
- The optional best-fit ellipse extension is not included in this submission version.
- Add screenshots of the final output to the `Screenshots` folder before packaging the submission, if screenshots are requested.
