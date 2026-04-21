#pragma once
#include <vector>

class Snake {
public:
    Snake();

    void Move();
    void Grow();
    void SetDirection(int dir);

    int GetX() const;
    int GetY() const;

    const std::vector<std::pair<int, int>>& GetTail() const;

private:
    int x, y;
    int direction;

    std::vector<std::pair<int, int>> tail;
};