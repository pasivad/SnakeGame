#include "Snake.h"

Snake::Snake() {
    x = 10;
    y = 10;
    direction = 0;
}

void Snake::SetDirection(int dir) {
    direction = dir;
}

void Snake::Move() {
    if (!tail.empty()) {
        tail.insert(tail.begin(), { x, y });
        tail.pop_back();
    }

    switch (direction) {
    case 1: x--; break;
    case 2: x++; break;
    case 3: y--; break;
    case 4: y++; break;
    }
}

void Snake::Grow() {
    tail.push_back({ x, y });
}

int Snake::GetX() const { return x; }
int Snake::GetY() const { return y; }

const std::vector<std::pair<int, int>>& Snake::GetTail() const {
    return tail;
}
