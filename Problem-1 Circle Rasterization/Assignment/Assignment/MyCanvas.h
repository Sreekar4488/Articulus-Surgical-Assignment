
#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"
#include <vector>

struct GridPoint
{
    double x;
    double y;
    int row;
    int column;
    bool selected;
};

class MyCanvas : public Canvas
{
public:
    MyCanvas();
    virtual ~MyCanvas();

    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMotion(int x, int y) override;

private:
    std::vector<GridPoint> points;

    bool dragging;
    bool circleExists;
    bool gridInitialized;

    double centerX;
    double centerY;
    double radius;

    int gridWidth;
    int gridHeight;

    void initializeGrid();
    void selectCirclePoints();
};

#endif // MyCanvas_h
