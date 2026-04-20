#include "raylib.h"
#include "bubble.hpp"
#include "Game.hpp"
#include <algorithm>
int main() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(1920, 1080, "Raylib OOP");
    SetWindowMinSize(800, 450);
    SetTargetFPS(60);
    
    srand((int)time(NULL));
    int time = 30;
    int best = 0;

    Game game;

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        if( time > 0 ) {
            time--;
            game.oneRun();
            DrawText(TextFormat("TIME: %03i", time/60), 50, 100, 50, DARKGRAY);
            if(time == 0) best = std::max(best, game.GetTotalScore());
        }
        else {
            int centerX = GetScreenWidth()/2, centerY = GetScreenHeight()/2;
            DrawText("GAME OVER",
                centerX - MeasureText("GAME OVER", 100)/2, 
                centerY - 300, 100, DARKGRAY);
            DrawText(TextFormat("YOUR SCORE: %03i", game.GetTotalScore()), 
                centerX - MeasureText("YOUR SCORE: 000", 100)/2, 
                centerY - 100, 100, DARKGRAY);
            DrawText(TextFormat("BEST SCORE: %03i", best), 
                centerX - MeasureText("YOUR SCORE: 000", 100)/2, 
                centerY + 100, 100, DARKGRAY);
            Rectangle btnBounds = { (float)centerX - 250, (float)centerY + 300 - 20, 500, 100 };
            bool isHover = CheckCollisionPointRec(GetMousePosition(), btnBounds);
            DrawRectangleRec(btnBounds, isHover ? GRAY : LIGHTGRAY);
            DrawRectangleLinesEx(btnBounds, 3, DARKGRAY);
            DrawText("RESTART", centerX - MeasureText("RESTART", 70)/2,
                centerY + 300, 70, BLACK);

            if (isHover && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                game = Game();    // 重置遊戲數據
                time = 3600; // 重置時間 (60秒)
            }
        }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
