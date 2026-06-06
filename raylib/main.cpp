#include <raylib.h>
#include <iostream>
#include"Game.h"

// main function
int main() {


    // Length and Width of Tetris Grid
    const int cellSize = 30;
    const int gridWidth = 15 * cellSize;
    const int gridHeight = 30 * cellSize;

    // Raylib Window 
    InitWindow(gridWidth+250, gridHeight, "Tetris");
    SetTargetFPS(60);
    Font font = LoadFontEx("Font/My Favourite Font",64,0,0);

    // Object of game
    MyTetrisGame game;

    while (!WindowShouldClose()) {

        // Input handling
        game.UserInput();
        game.Auto_Move_Down();


        // Drawing
        BeginDrawing();
        ClearBackground(BLACK);

        // Score Display
        DrawTextEx(font, "Score", { 520,20 }, 38, 2, WHITE);
        DrawRectangleRounded({ 490,65,170,60 }, 0.3, 6, DARKPURPLE);
        DrawTextEx(font, TextFormat("%d", game.getScore()), { 520,75 }, 38, 2, WHITE);

        // Rate per square fall Display
        DrawTextEx(font, "Fall Rate", { 500,175 }, 38, 2, WHITE);
        DrawRectangleRounded({ 490,230,170,60 }, 0.3, 6, DARKPURPLE);
        DrawTextEx(font, TextFormat("%.2f", game.getRatePerSquareFall()), { 520, 240 }, 38, 2, WHITE);

        // Level Display
        DrawTextEx(font, "Level", { 530,335 }, 38, 2, WHITE);
        DrawRectangleRounded({ 490,385,170,60 }, 0.3, 6, DARKPURPLE);
        DrawTextEx(font, TextFormat("%d", game.getLevel()), { 520,400 }, 38, 2, WHITE);

        // Completed Lines Display
        DrawTextEx(font, "Lines", { 535,495 }, 38, 2, WHITE);
        DrawRectangleRounded({ 490,545,170,60 }, 0.3, 6, DARKPURPLE);
        DrawTextEx(font, TextFormat("%d", game.getCompletedLines()), { 520,560 }, 38, 2, WHITE);


        game.Draw();
        DrawRectangleLines(0, 0, gridWidth, gridHeight, WHITE);

        //GAME OVER MESSAGE
        if (game.game_over()==true) {
            DrawTextEx(font, "GAME", { 500,670 }, 50, 7, MAROON);
            DrawTextEx(font, "OVER", { 500,770 }, 50, 7, MAROON);

            BeginDrawing();
            EndDrawing();
            WaitTime(5.0f);
            break;
        }
        EndDrawing();
    }

    // Closing raylib Window
    CloseWindow();
    return 0;
}



