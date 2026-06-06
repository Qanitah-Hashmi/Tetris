#include"Shape4.h"

// Shape 4
ShapeO::ShapeO()
{
    id = 4;
    width = 2;
    height = 2;
    cells[0][0] = 1;
    cells[0][1] = 1;
    cells[1][0] = 1;
    cells[1][1] = 1;
    Move(0, 10);
}
