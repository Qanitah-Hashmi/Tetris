#include "Well.h"
#include <iostream>

//Constructor
Well::Well()
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            TetrisGrid[i][j] = 0;
        }
    }
}

// Cell Color Initialization
const Color Well::cell_color[8] = 
{
    {26,31,40,225},    // 0 = No Shape   cells with value '0'
    {47,230,23,255},   // 1 = I     shape 1
    {232,18,18,255},   // 2 = J     shape 2
    {226,116,17,255},  // 3 = L     shape 3
    {237,234,4,255},   // 4 = O     shape 4
    {200,122,255,255},  // 5 = S     shape 5
    { 21,204,209,255 },  // 6 = T     shape 6
    {255,109,194,255}    // 7 = Z     shape 7
};

const Color& Well::getColor(int index) 
{
    return cell_color[index];
}


// Drawing Grid 
void Well::Draw_grid() const 
{
    for (int r = 0; r < rows; r++) 
    {
        for (int c = 0; c < cols; c++) 
        {
            int blockType = TetrisGrid[r][c];
            DrawRectangle(  c * cell_size + 1,r * cell_size + 1,cell_size - 1,cell_size - 1,cell_color[0]);

            if (blockType > 0) 
            {
                DrawRectangle( c * cell_size + 1,r * cell_size + 1,cell_size - 2,cell_size - 2, cell_color[blockType]);
            }
        }
    }
}

// Out of Bound Check
bool Well::valid_position_check(int r, int c) const 
{
        return (r >= 0 && r < rows && c >= 0 && c < cols);
}

// Empty Cell Checking
bool  Well ::empty_cell_check(int r, int c) const
{
    if (r >= 0 && r < rows && c >= 0 && c < cols) 
    {
        return (TetrisGrid[r][c] == 0);
    }
    else 
    {
        return false;
    }
}

// Row Completetion and Clearance Check
bool Well::completed_row_check(int r)
{
    for (int j = 0; j < cols; j++)
    {
        if (TetrisGrid[r][j] == 0)
            return false;
    }
    return true;
}
void Well::remove_completed_row(int r)
{
    for (int j = 0; j < cols; j++)
        TetrisGrid[r][j] = 0;
}
void Well:: move_incompleted_row_down(int r, int num_r)
{
    for (int j = 0; j < cols; j++)
    {
        TetrisGrid[r + num_r][j] = TetrisGrid[r][j];
        TetrisGrid[r][j] = 0;
    }
}
int Well::clear_all_completed_rows()
{
    int completed_rows = 0;
    for (int i = rows - 1; i >= 0; i--)
    {
        if (completed_row_check(i))
        {
            remove_completed_row(i);
            completed_rows++;
        }
        else if (completed_rows > 0)
        {
            move_incompleted_row_down(i, completed_rows);
        }
    }

    return completed_rows;
}


// Getter functions
int Well::GetRows() const
{
    return rows; 
}
int Well::GetCols() const 
{
    return cols; 
}

//Setter function
void Well::SetCell(int r, int c, int shapeType) 
{
    if (r >= 0 && r < rows && c >= 0 && c < cols) 
    {
        TetrisGrid[r][c] = shapeType;
    }
}