#pragma once
#include <raylib.h>
#include"Well.h"

const int MAX_CELLS = 4;              // All shapes has a maximum of 4 cells (blocks)

class Shapes {
protected:
    int cellSize;
    int rotationState;
    int id;
    Color colors[8];
    int cells[4][4];                 // Maximum size for all shapes (4x4)   
    int width;
    int height;
    float rowOffset;
    float colOffset;

public:

    virtual ~Shapes() = default;
    Shapes();
    virtual void Draw(int offsetX, int offsetY);
     virtual void Rotate_shape();
    void Move(float r, float c);
    void GetCellPosition(int positions[MAX_CELLS][2]) const; 
    bool ValidMove(float dr,float dc, const Well& grid) const;
    int getId();

};




