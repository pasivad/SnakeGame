#include "Fruit.h"
#include <cstdlib>

Fruit::Fruit() {
    x = 5;
    y = 5;
}

void Fruit::Respawn(int width, int height) {
    x = rand() % width;
    y = rand() % height;
}

int Fruit::GetX() const { return x; }
int Fruit::GetY() const { return y; }
