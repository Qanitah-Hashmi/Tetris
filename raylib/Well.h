#ifndef GRID_H  
#define GRID_H

#include <raylib.h>

class Well {

private:

    static const int rows = 30;
    static const int cols = 15;
    static const int cell_size = 30;
    int TetrisGrid[30][15];
    static const Color cell_color[8];

public:

    Well();
    void SetCell(int r, int c, int shapeType);
    static const Color& getColor(int index);
    void Draw_grid() const;
    bool valid_position_check(int row, int col) const;

    bool empty_cell_check(int r, int c) const;
    int GetRows() const;
    int GetCols() const;
    bool completed_row_check(int r);
    void remove_completed_row(int r);
    void move_incompleted_row_down(int r, int num_r);
    int clear_all_completed_rows();
};

#endif