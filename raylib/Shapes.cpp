#include "Shapes.h"
#include<raylib.h>


Shapes::Shapes():cellSize(30),rotationState(0),width(0),height(0),rowOffset(0),colOffset(0),id(0){

    // Initialize all cells to 0
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            cells[i][j] = 0;
        }
    }

    // Initializing colors for shapes 

    colors[0] = DARKGRAY;
    colors[1] = GREEN;
    colors[2] = RED;
    colors[3] = ORANGE;
    colors[4] = YELLOW;
    colors[5] = PURPLE;
    colors[6] = SKYBLUE;
    colors[7] = PINK;
}

// Drawing shapes
void Shapes::Draw(int offsetX, int offsetY) 
{
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            if (cells[y][x] == 1) 
            {
                DrawRectangle((offsetX + colOffset + x) * cellSize + 1,(offsetY + rowOffset + y) * cellSize + 1, 
                    cellSize - 1, cellSize - 1, colors[id] );
            }
        }
    }
}

// Shape Roattion by 90 degree clockwise
void Shapes::Rotate_shape()
{

    int rotated[4][4] = { 0 };

    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++) 
        {
            rotated[x][height - 1 - y] = cells[y][x];
        }
    }

    for (int y = 0; y < 4; y++) 
    {
        for (int x = 0; x < 4; x++)
        {
            cells[y][x] = rotated[y][x];
        }
    }

    int temp = width;
    width = height;
    height = temp;
}


// Movement function
void Shapes::Move(float r, float c) {
    rowOffset += r;
    colOffset += c;
}

// To Get Cell Position of Shape
void Shapes::GetCellPosition(int positions[MAX_CELLS][2]) const
{
    int count = 0;
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            if (cells[y][x] == 1)
            {
                positions[count][0] = y + rowOffset; // Row position
                positions[count][1] = x + colOffset; // Column position
                count++;
                if (count >= MAX_CELLS) return;
            }
        }
    }
}

// Check for valid movement of the shape
bool Shapes::ValidMove(float dr, float dc, const Well& grid) const
{
    int positions[MAX_CELLS][2];
    GetCellPosition(positions);

    for (int i = 0; i < MAX_CELLS; i++)
    {
        int newRow = positions[i][0] + static_cast<int>(dr);
        int newCol = positions[i][1] + static_cast<int>(dc);

        if (newRow >= grid.GetRows() || !grid.empty_cell_check(newRow, newCol))
        {
            return false;
        }
    }
    return true;
}

// Getter function
int Shapes::getId()
{
    return id;
}

