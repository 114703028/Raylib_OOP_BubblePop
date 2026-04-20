#pragma once
#include <iostream>
#include "raylib.h"
class Bubble {
    inline static const Color COLORS[] = { RED, ORANGE, YELLOW, GREEN, BLUE, PURPLE };
    inline static const int SCORE_VALUES[] = { 1, 2, 3, 5, 7, 10 };
    inline static const int SIZES[] = { 80, 70, 60, 50, 40, 30 };
    int positionX, positionY;
    int state, radius, lifespan;
public: 
    //建構子
    Bubble(int screenW, int screenH, int lifespan) : lifespan(lifespan) {
        //設定位置，避免碰到邊界
        screenW -= 100, screenH -= 100;
        positionX = rand() % screenW + 50;
        positionY = rand() % screenH + 50;

        state = rand() % 6;
        radius = SIZES[state];
    }
    //畫出泡泡
    void Draw() {
        // 泡泡本體
        DrawCircleGradient(positionX, positionY, (float)radius, WHITE, COLORS[state]);
        // 泡泡反光 (左上角的小白點)
        DrawEllipse(positionX - radius/4, positionY - radius/3, 10, 5, ColorAlpha(WHITE, 0.8f));
        lifespan--;
    }
    //取得泡泡壽命
    int GetLifespan() { return lifespan; }
    //取得泡泡分數
    int GetScore() { return SCORE_VALUES[state]; }
    //確認滑鼠點擊到泡泡
    bool CheckClick() {
        if(!IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) return false;
        Vector2 mousePos = GetMousePosition();
        float dx = mousePos.x - (float)positionX;
        float dy = mousePos.y - (float)positionY;
        float distance = sqrtf(dx * dx + dy * dy);
        return distance <= (float)radius;
    }
};