#include"Game.h"
#include<random>
#include"Shape1.h"
#include"Shape2.h"
#include"Shape3.h"
#include"Shape4.h"
#include"Shape5.h"
#include"Shape6.h"
#include"Shape7.h"

//Constructor
MyTetrisGame::MyTetrisGame() {
    sh[0] = new ShapeI();
    sh[1] = new ShapeJ();
    sh[2] = new ShapeL();
    sh[3] = new ShapeO();
    sh[4] = new ShapeS();
    sh[5] = new ShapeT();
    sh[6] = new ShapeZ();

    current_shape = *getRandomShape(); 
    next_shape = *getRandomShape();
    score = 0;
    completed_lines = 0;
    level = 1;
    moveInterval = 1.0f;
}

// Destructor
MyTetrisGame::~MyTetrisGame()
{
   /* if (sh != nullptr)
        delete[]sh;*/
}

// Random Shape generation
Shapes* MyTetrisGame::getRandomShape()
{
    int random_shape_no = rand() % 7;
    return sh[random_shape_no];
}

// DRAW grid and shape
void MyTetrisGame::Draw()
{
	grd.Draw_grid();
	current_shape.Draw(0,0);
}

// KEY INPUTS
void MyTetrisGame::UserInput()
{
    if (IsKeyPressed(KEY_RIGHT))
    {
        if (current_shape.ValidMove(0, 1, grd))
        {
            current_shape.Move(0, 1);
        }
    }
    if (IsKeyPressed(KEY_LEFT))
    {
        if (current_shape.ValidMove(0, -1, grd)) 
        {
            current_shape.Move(0, -1);
        }
    }
    if (IsKeyPressed(KEY_DOWN)) 
    {
        while (true)
        {
            if (current_shape.ValidMove(1, 0, grd) == true)
            {
                current_shape.Move(1, 0);
            }
            else
                break;
        }
    }
    if (IsKeyPressed(KEY_UP)) 
    {
        // For rotation, we need to check after rotating
        current_shape.Rotate_shape();
        if (!current_shape.ValidMove(0, 0, grd))
        {
            // Undo rotation if it causes collision
            current_shape.Rotate_shape(); // Rotate back
            current_shape.Rotate_shape(); // These 3 rotations = 1 inverse rotation
            current_shape.Rotate_shape();
        }

    }
}

// Automatic movement of shapes
void MyTetrisGame::Auto_Move_Down() 
{

    static float accumulatedTime = 0;

    accumulatedTime += GetFrameTime();

    if (accumulatedTime >= moveInterval)
    {
        if (current_shape.ValidMove(1, 0, grd)) 
        {
            current_shape.Move(1, 0);
        }
        else 
        {
            // Lock current shape to grid first
            fix_current_shape();
            // Then spawn new shape
            current_shape = *getRandomShape();
        }
        accumulatedTime = 0;
    }
}

// Locking the shape
void MyTetrisGame::fix_current_shape()
{

    // Get all block positions of current shape
    check_game_over();
    if (game_over() == true)
    {
        return ;
    }
    int positions[MAX_CELLS][2];
    current_shape.GetCellPosition(positions);

    // Lock each block into grid
    for (int i = 0; i < MAX_CELLS; i++) 
    {
        int row = positions[i][0];
        int col = positions[i][1];

        // Only lock if position is valid
        if (row >= 0 && row < grd.GetRows() && col >= 0 && col < grd.GetCols())
        {
            grd.SetCell(row, col, current_shape.getId());
        }
    }

    // Check for completed lines
   int val= grd.clear_all_completed_rows();
   UpdateScore(val);

}

// Game Over Check
bool MyTetrisGame:: game_over()const
{
    return gameOver;
}
void MyTetrisGame::check_game_over()
{
    if (!current_shape.ValidMove(0, 0, grd))
        gameOver = true;
}

// Score,Level,Line Update
void MyTetrisGame::UpdateScore(int comp_r)
{
    score += (100*comp_r);
    level = score / 1000+1;
    if (level == 9)
    {
        level = 1;
        score = 0;
        completed_lines = 0;

        Font font = LoadFontEx("Font/My Favourite Font", 64, 0, 0);
        DrawTextEx(font, "GAME", { 500,670 }, 50, 7, BROWN);
        DrawTextEx(font, "RESTART", { 455,770 }, 50, 5, DARKBROWN);
    }
    moveInterval = 1.0f - level * 0.1+0.1;
    completed_lines = score / 100;
}

// Getter functions
int MyTetrisGame::getScore()
{
    return score;
}
int MyTetrisGame::getLevel()
{
    return level;
}
int MyTetrisGame::getCompletedLines()
{
    return completed_lines;
}
float MyTetrisGame::getRatePerSquareFall()
{
    return moveInterval;
}