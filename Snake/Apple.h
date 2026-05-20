#pragma once
#include <utility> 
#include <random>

class Apple
{
public:
    Apple();
    int GetX();
    int GetY();
    void GenerateRandomPosition();
private:
    Position position;
    std::random_device device;
    std::mt19937 engine;
    std::uniform_int_distribution<> distX;
    std::uniform_int_distribution<> distY;
};