#include"Shape5.h"

// Shape 5
ShapeS::ShapeS()
{
    id = 5;
    width = 3;
    height = 3;
    cells[0][1] = 1;
    cells[0][2] = 1;
    cells[1][0] = 1;
    cells[1][1] = 1;
    Move(0, 10);
}
