#include"Shape6.h"

// Shape 6
ShapeT::ShapeT()
{
    id = 6;
    width = 3;
    height = 3;
    cells[0][1] = 1;
    cells[1][0] = 1;
    cells[1][1] = 1;
    cells[1][2] = 1;
    Move(0, 10);
}


// Shape 7
ShapeZ::ShapeZ()
{
    id = 7;
    width = 3;
    height = 3;
    cells[0][0] = 1;
    cells[0][1] = 1;
    cells[1][1] = 1;
    cells[1][2] = 1;
    Move(0, 10);
}