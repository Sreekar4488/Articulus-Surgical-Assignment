
#include "MyCanvas.h"
#include <iostream>
#include <cmath>
#include <cstdlib>
#include <algorithm>
#include <limits>

// Solve a 3 x 3 system using Gaussian elimination
// with partial pivoting.
static bool solve3x3(double matrix[3][4], double result[3])
{
    double matrixScale = 0.0;

    for (int row = 0; row < 3; row++)
    {
        for (int column = 0; column < 3; column++)
        {
            matrixScale = std::max(
                matrixScale,
                std::fabs(matrix[row][column])
            );
        }
    }

    if (matrixScale == 0.0)
        return false;

    // Forward elimination with partial pivoting
    for (int column = 0; column < 3; column++)
    {
        int pivotRow = column;
        double largestValue =
            std::fabs(matrix[column][column]);

        for (int row = column + 1; row < 3; row++)
        {
            double value =
                std::fabs(matrix[row][column]);

            if (value > largestValue)
            {
                largestValue = value;
                pivotRow = row;
            }
        }

        // Singular or nearly singular system
        if (largestValue < matrixScale * 1e-12)
            return false;

        // Swap rows
        if (pivotRow != column)
        {
            for (int j = 0; j < 4; j++)
            {
                std::swap(
                    matrix[column][j],
                    matrix[pivotRow][j]
                );
            }
        }

        // Eliminate values below the pivot
        for (int row = column + 1; row < 3; row++)
        {
            double factor =
                matrix[row][column] /
                matrix[column][column];

            for (int j = column; j < 4; j++)
            {
                matrix[row][j] -=
                    factor * matrix[column][j];
            }
        }
    }

    // Back substitution
    for (int row = 2; row >= 0; row--)
    {
        double value = matrix[row][3];

        for (int column = row + 1; column < 3; column++)
        {
            value -=
                matrix[row][column] * result[column];
        }

        if (std::fabs(matrix[row][row]) < 1e-12)
            return false;

        result[row] = value / matrix[row][row];
    }

    return true;
}

MyCanvas::MyCanvas()
    : gridInitialized(false),
    fitValid(false),
    gridWidth(0),
    gridHeight(0),
    fittedCenterX(0.0),
    fittedCenterY(0.0),
    fittedRadius(0.0)
{
}

MyCanvas::~MyCanvas()
{
}

// Create the 20 x 20 grid
void MyCanvas::initializeGrid()
{
    // Preserve selections if the window is resized
    std::vector<bool> oldSelection;

    for (const auto& point : points)
    {
        oldSelection.push_back(point.selected);
    }

    points.clear();

    const int rows = 20;
    const int columns = 20;
    const double margin = 30.0;

    double availableWidth =
        std::max(1.0, static_cast<double>(_width) - 2.0 * margin);

    double availableHeight =
        std::max(1.0, static_cast<double>(_height) - 2.0 * margin);

    // Keep equal spacing in both directions
    double spacing = std::min(
        availableWidth / (columns - 1),
        availableHeight / (rows - 1)
    );

    double gridSize = spacing * (columns - 1);

    double startX = (_width - gridSize) / 2.0;
    double startY = (_height - gridSize) / 2.0;

    int index = 0;

    for (int row = 0; row < rows; row++)
    {
        for (int column = 0; column < columns; column++)
        {
            GridPoint point;

            point.x = startX + column * spacing;
            point.y = startY + row * spacing;

            point.row = row;
            point.column = column;

            point.selected =
                (index < static_cast<int>(oldSelection.size()))
                ? oldSelection[index]
                : false;

            points.push_back(point);
            index++;
        }
    }

    fitValid = false;
}

// Reset all selected points
void MyCanvas::resetGrid()
{
    for (auto& point : points)
    {
        point.selected = false;
    }

    fitValid = false;

    std::cout << "Grid reset successfully." << std::endl;
}

// Calculate the best-fit circle
void MyCanvas::generateBestFitCircle()
{
    int selectedCount = 0;

    double sumX = 0.0;
    double sumY = 0.0;
    double sumXX = 0.0;
    double sumXY = 0.0;
    double sumYY = 0.0;
    double sumZ = 0.0;
    double sumXZ = 0.0;
    double sumYZ = 0.0;

    // Collect selected points and calculate sums
    for (const auto& point : points)
    {
        if (!point.selected)
            continue;

        double x = point.x;
        double y = point.y;

        double z = -(x * x + y * y);

        selectedCount++;

        sumX += x;
        sumY += y;
        sumXX += x * x;
        sumXY += x * y;
        sumYY += y * y;

        sumZ += z;
        sumXZ += x * z;
        sumYZ += y * z;
    }

    fitValid = false;

    // At least three points are required
    if (selectedCount < 3)
    {
        std::cout
            << "Select at least 3 points before pressing G."
            << std::endl;
        return;
    }

    // Normal equations for:
    // x*x + y*y + A*x + B*y + C = 0
    double matrix[3][4] =
    {
        { sumXX, sumXY, sumX, sumXZ },
        { sumXY, sumYY, sumY, sumYZ },
        { sumX,  sumY,  static_cast<double>(selectedCount), sumZ }
    };

    double result[3] = { 0.0, 0.0, 0.0 };

    // Solve the equations
    if (!solve3x3(matrix, result))
    {
        std::cout
            << "Cannot calculate the circle. "
            << "Selected points may be collinear."
            << std::endl;
        return;
    }

    double A = result[0];
    double B = result[1];
    double C = result[2];

    // Calculate circle centre
    double centerX = -A / 2.0;
    double centerY = -B / 2.0;

    // Calculate radius
    double radiusSquared =
        (A * A + B * B) / 4.0 - C;

    if (radiusSquared <= 0.0 ||
        !std::isfinite(radiusSquared) ||
        !std::isfinite(centerX) ||
        !std::isfinite(centerY))
    {
        std::cout
            << "Invalid circle. Try selecting different points."
            << std::endl;
        return;
    }

    double radius = std::sqrt(radiusSquared);

    if (!std::isfinite(radius))
    {
        std::cout << "Invalid circle radius." << std::endl;
        return;
    }

    fittedCenterX = centerX;
    fittedCenterY = centerY;
    fittedRadius = radius;

    fitValid = true;

    std::cout << "\nBest-Fit Circle Generated!" << std::endl;
    std::cout << "Selected points: " << selectedCount << std::endl;
    std::cout << "Center X: " << fittedCenterX << std::endl;
    std::cout << "Center Y: " << fittedCenterY << std::endl;
    std::cout << "Radius: " << fittedRadius << std::endl;
}

// Display grid and best-fit circle
void MyCanvas::display()
{
    // Initialize or rebuild the grid when window size changes
    if (!gridInitialized ||
        gridWidth != static_cast<int>(_width) ||
        gridHeight != static_cast<int>(_height))
    {
        initializeGrid();

        gridWidth = static_cast<int>(_width);
        gridHeight = static_cast<int>(_height);

        gridInitialized = true;
    }

    clear();

    // Draw all 400 grid points
    for (const auto& point : points)
    {
        if (point.selected)
        {
            drawPoint(
                static_cast<GLint>(std::lround(point.x)),
                static_cast<GLint>(std::lround(point.y)),
                0, 0, 255
            );
        }
        else
        {
            drawPoint(
                static_cast<GLint>(std::lround(point.x)),
                static_cast<GLint>(std::lround(point.y)),
                127, 127, 127
            );
        }
    }

    // Draw the calculated best-fit circle
    if (fitValid)
    {
        glLineWidth(2.0f);

        drawCircle(
            static_cast<GLint>(std::lround(fittedCenterX)),
            static_cast<GLint>(std::lround(fittedCenterY)),
            static_cast<GLuint>(std::lround(fittedRadius)),
            255, 0, 0
        );

        glLineWidth(1.3f);
    }

    swapBuffers();
}

// Handle mouse clicks to select or deselect grid points
void MyCanvas::onMouseButton(
    int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON ||
        state != GLUT_DOWN)
    {
        return;
    }

    if (points.empty())
        return;

    std::size_t nearestIndex = 0;

    double minimumDistance =
        std::numeric_limits<double>::max();

    // Find the nearest grid point
    for (std::size_t i = 0; i < points.size(); i++)
    {
        double dx = points[i].x - x;
        double dy = points[i].y - y;

        double distance = dx * dx + dy * dy;

        if (distance < minimumDistance)
        {
            minimumDistance = distance;
            nearestIndex = i;
        }
    }

    const double margin = 30.0;

    double availableWidth =
        std::max(1.0, static_cast<double>(_width) - 2.0 * margin);

    double availableHeight =
        std::max(1.0, static_cast<double>(_height) - 2.0 * margin);

    double spacing = std::min(
        availableWidth / 19.0,
        availableHeight / 19.0
    );

    // Avoid selecting a point when the click is too far away
    double maximumClickDistance = spacing * 0.5;

    if (minimumDistance >
        maximumClickDistance * maximumClickDistance)
    {
        std::cout
            << "Click closer to a grid point."
            << std::endl;
        return;
    }

    // Toggle selected state
    points[nearestIndex].selected =
        !points[nearestIndex].selected;

    // A changed selection invalidates the previous fit
    fitValid = false;

    refresh();
}

// No mouse-drag operation is needed for Problem 2
void MyCanvas::onMouseMotion(int x, int y)
{
    (void)x;
    (void)y;
}

// Keyboard controls: G = Generate, C = Clear
void MyCanvas::onKeyboard(
    unsigned char key, int x, int y)
{
    (void)x;
    (void)y;

    if (key == 27)
    {
        std::exit(0);
    }
    else if (key == 'g' || key == 'G')
    {
        generateBestFitCircle();
    }
    else if (key == 'c' || key == 'C')
    {
        resetGrid();
    }

    refresh();
}
