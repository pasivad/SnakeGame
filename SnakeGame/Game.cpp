#include "Game.h"

#include <iostream>
#include <vector>
#include <string>
#include <thread>
#include <chrono>
#include <conio.h>
#include <windows.h>

Game::Game() {
    gameOver = false;
    width = 20;
    height = 20;

    screen.assign(height + 2, std::string(width + 2, ' '));

    HideCursor();

    fruit.Respawn(width, height);
}

void Game::Run() {
    while (!gameOver) {
        Input();
        Update();
        Render();

        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

void Game::Input() {
    if (_kbhit()) {
        switch (_getch()) {
        case 'a': snake.SetDirection(1); break;
        case 'd': snake.SetDirection(2); break;
        case 'w': snake.SetDirection(3); break;
        case 's': snake.SetDirection(4); break;
        case 'x': gameOver = true; break;
        }
    }
}

void Game::Update() {
    snake.Move();

    // fruit collision
    if (snake.GetX() == fruit.GetX() &&
        snake.GetY() == fruit.GetY()) {

        snake.Grow();
        fruit.Respawn(width, height);
		score.IncreaseScore();
    }

    // wall collision
    if (snake.GetX() < 0 || snake.GetX() >= width ||
        snake.GetY() < 0 || snake.GetY() >= height) {
        gameOver = true;
    }
}

void Game::Render() {
    ClearBuffer();

    // borders
    for (int x = 0; x < width + 2; x++) {
        screen[0][x] = '#';
        screen[height + 1][x] = '#';
    }

    for (int y = 0; y < height + 2; y++) {
        screen[y][0] = '#';
        screen[y][width + 1] = '#';
    }

    // fruit
    screen[fruit.GetY() + 1][fruit.GetX() + 1] = 'F';

    // snake head
    screen[snake.GetY() + 1][snake.GetX() + 1] = 'O';

    // snake tail
    for (auto& t : snake.GetTail()) {
        screen[t.second + 1][t.first + 1] = 'o';
    }

    // move cursor to top-left (no flicker)
    COORD topLeft = { 0, 0 };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), topLeft);

    std::cout << "Score: " + std::to_string(score.currentScore) << '\n';

    // print
    for (auto& row : screen) {
        std::cout << row << "\n";
    }
}

void Game::ClearBuffer() {
    for (int i = 0; i < height + 2; i++) {
        screen[i] = std::string(width + 2, ' ');
    }
}

void Game::HideCursor() {
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;

    SetConsoleCursorInfo(console, &info);
}
