
#include "MyCanvas.h"
#include <iostream>
#include <cmath>
#include <cstdlib>
#include <algorithm>
#include <limits>

MyCanvas::MyCanvas()
    : dragging(false),
    circleExists(false),
    gridInitialized(false),
    centerX(0.0),
    centerY(0.0),
    radius(0.0),
    gridWidth(0),
    gridHeight(0)
{
}

MyCanvas::~MyCanvas()
{
}

// Create the 20 x 20 grid
void MyCanvas::initializeGrid()
{
    points.clear();

    const int rows = 20;
    const int columns = 20;
    const double margin = 30.0;

    const double spacingX =
        (_width - 2.0 * margin) / (columns - 1);

    const double spacingY =
        (_height - 2.0 * margin) / (rows - 1);

    for (int row = 0; row < rows; row++)
    {
        for (int column = 0; column < columns; column++)
        {
            GridPoint point;

            point.x = margin + column * spacingX;
            point.y = margin + row * spacingY;

            point.row = row;
            point.column = column;
            point.selected = false;

            points.push_back(point);
        }
    }
}

// Select nearest grid points along the circle



void MyCanvas::selectCirclePoints()
{
    // Reset all grid points
    for (auto& point : points)
    {
        point.selected = false;
    }

    if (points.empty())
        return;

    // Handle a zero-radius circle
    if (radius <= 0.0)
    {
        std::size_t nearestIndex = 0;
        double minimumDistance =
            std::numeric_limits<double>::max();

        for (std::size_t i = 0; i < points.size(); i++)
        {
            double dx = points[i].x - centerX;
            double dy = points[i].y - centerY;

            double distance = dx * dx + dy * dy;

            if (distance < minimumDistance)
            {
                minimumDistance = distance;
                nearestIndex = i;
            }
        }

        points[nearestIndex].selected = true;
        return;
    }

    const double pi = std::acos(-1.0);

    const double spacingX = (_width - 60.0) / 19.0;
    const double spacingY = (_height - 60.0) / 19.0;

    if (spacingX <= 0.0 || spacingY <= 0.0)
        return;

    const double averageSpacing =
        (spacingX + spacingY) / 2.0;

    // Calculate evenly spaced positions around circumference
    int sampleCount = static_cast<int>(
        std::ceil(2.0 * pi * radius / averageSpacing)
        );

    sampleCount = std::max(12, sampleCount);
    sampleCount = std::min(
        sampleCount, 2000
    );

    // Maximum acceptable distance to a grid point
    const double maximumDistanceSquared =
        0.25 * (spacingX * spacingX + spacingY * spacingY);

    // Find the closest unused grid point for each sample
    for (int sample = 0; sample < sampleCount; sample++)
    {
        double angle =
            2.0 * pi * sample / sampleCount;

        double targetX =
            centerX + radius * std::cos(angle);

        double targetY =
            centerY + radius * std::sin(angle);

        std::size_t nearestIndex = points.size();

        double minimumDistance =
            std::numeric_limits<double>::max();

        for (std::size_t i = 0; i < points.size(); i++)
        {
            if (points[i].selected)
                continue;

            double dx = points[i].x - targetX;
            double dy = points[i].y - targetY;

            double distance = dx * dx + dy * dy;

            if (distance < minimumDistance)
            {
                minimumDistance = distance;
                nearestIndex = i;
            }
        }

        // Select only a nearby grid point
        if (nearestIndex != points.size() &&
            minimumDistance <= maximumDistanceSquared)
        {
            points[nearestIndex].selected = true;
        }
    }
}




// Display the grid and circles
void MyCanvas::display()
{
    // Rebuild grid when window size changes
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

    bool hasSelectedPoint = false;

    double innerRadius =
        std::numeric_limits<double>::max();

    double outerRadius = 0.0;

    // Draw grid points and calculate inner/outer radii
    for (const auto& point : points)
    {
        if (point.selected)
        {
            drawPoint(
                static_cast<GLint>(std::lround(point.x)),
                static_cast<GLint>(std::lround(point.y)),
                0, 0, 255
            );

            double dx = point.x - centerX;
            double dy = point.y - centerY;

            double distance =
                std::sqrt(dx * dx + dy * dy);

            if (distance < innerRadius)
                innerRadius = distance;

            if (distance > outerRadius)
                outerRadius = distance;

            hasSelectedPoint = true;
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

    if (dragging || circleExists)
    {
        // Original circle: thick blue
        glLineWidth(3.0f);

        drawCircle(
            static_cast<GLint>(std::lround(centerX)),
            static_cast<GLint>(std::lround(centerY)),
            static_cast<GLuint>(std::lround(radius)),
            0, 0, 255
        );

        // Inner and outer circles: thin red
        if (circleExists && hasSelectedPoint)
        {
            glLineWidth(1.0f);

            drawCircle(
                static_cast<GLint>(std::lround(centerX)),
                static_cast<GLint>(std::lround(centerY)),
                static_cast<GLuint>(std::lround(innerRadius)),
                255, 0, 0
            );

            drawCircle(
                static_cast<GLint>(std::lround(centerX)),
                static_cast<GLint>(std::lround(centerY)),
                static_cast<GLuint>(std::lround(outerRadius)),
                255, 0, 0
            );
        }

        glLineWidth(1.3f);
    }

    swapBuffers();
}

// Handle mouse clicks
void MyCanvas::onMouseButton(
    int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON)
    {
        if (state == GLUT_DOWN)
        {
            dragging = true;
            circleExists = false;

            centerX = x;
            centerY = y;
            radius = 0.0;

            // Reset grid selections
            for (auto& point : points)
            {
                point.selected = false;
            }
        }
        else if (state == GLUT_UP)
        {
            // Update radius using release position
            double dx = x - centerX;
            double dy = y - centerY;

            radius = std::sqrt(dx * dx + dy * dy);

            dragging = false;
            circleExists = true;

            // Select nearest grid points
            selectCirclePoints();
        }
    }

    refresh();
}

// Handle mouse dragging
void MyCanvas::onMouseMotion(int x, int y)
{
    if (dragging)
    {
        double dx = x - centerX;
        double dy = y - centerY;

        radius = std::sqrt(dx * dx + dy * dy);
    }

    refresh();
}

// Handle keyboard input
void MyCanvas::onKeyboard(
    unsigned char key, int x, int y)
{
    (void)x;
    (void)y;

    if (key == 27)
    {
        std::exit(0);
    }

    refresh();
}
