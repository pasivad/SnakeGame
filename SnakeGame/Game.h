#pragma once

#include <vector>
#include <string>
#include "Snake.h"
#include "Fruit.h"
#include "Score.h"


class Game {
public:
    Game();
    void Run();

private:
    void Input();
    void Update();
    void Render();
	void ClearBuffer();
    void HideCursor();

    bool gameOver;

    int width;
    int height;
    std::vector<std::string> screen;

    Snake snake;
    Fruit fruit;
    Score score;
};