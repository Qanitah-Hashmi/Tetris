#pragma once

#include"Well.h"
#include"Shapes.h"

class MyTetrisGame {

private:

    Well grd;
    Shapes* sh[7];  
    Shapes current_shape;
    Shapes next_shape;
    bool gameOver;
    int score;
    int level;
    int completed_lines;
    float moveInterval;

public:

    MyTetrisGame();
    ~MyTetrisGame();  
    Shapes* getRandomShape();
    void Draw();
    void UserInput();
    void Auto_Move_Down();
    void fix_current_shape();
    bool game_over()const;
    void check_game_over();
    void UpdateScore(int comp_r);
    int getScore();
    int getLevel();
    int getCompletedLines();
    float getRatePerSquareFall();

};