#pragma once
#include <iostream>
#include "raylib.h"
class Game {
    Bubble bubble;
    int score = 0;
    int bubbleLifespan = 110;
public: 
    //建構子
    Game() : bubble(GetScreenWidth(), GetScreenHeight(), 110) {}
    //一幀
    void oneRun() {
        bubble.Draw();
        // 移除邏輯：點擊消失 OR 壽命結束
        if (bubble.CheckClick() || !bubble.GetLifespan()) {
            if(bubble.GetLifespan()) this->score += bubble.GetScore();
            bubbleLifespan--;
            bubble = Bubble(GetScreenWidth(), GetScreenHeight(), bubbleLifespan);
        }
        DrawText(TextFormat("SCORE: %03i", score), 50, 20, 50, DARKGRAY);
    }
    //取得遊戲分數
    int GetTotalScore() { return score; }
};