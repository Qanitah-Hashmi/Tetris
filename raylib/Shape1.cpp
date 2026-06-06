# include "Shape1.h"

ShapeI::ShapeI()
{
    id = 1;
    width = 4;
    height = 4;
    cells[1][0] = 1;
    cells[1][1] = 1;
    cells[1][2] = 1;
    cells[1][3] = 1;
    Move(-1, 10);
}