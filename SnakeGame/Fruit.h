#pragma once

class Fruit {
public:
    Fruit();

    void Respawn(int width, int height);

    int GetX() const;
    int GetY() const;

private:
    int x, y;
};
