#include"Shape3.h"

// Shape 3
ShapeL::ShapeL()
{
    id = 3;
    width = 3;
    height = 3;
    cells[0][2] = 1;
    cells[1][0] = 1;
    cells[1][1] = 1;
    cells[1][2] = 1;
    Move(0, 10);
}
