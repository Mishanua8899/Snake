#pragma once
#include <vector>

#include "Snake.h"
#include "Apple.h"

class Field 
{
public:
    Field();
    void RenderField(Snake& snake, Apple& apple);
    void ClearField();
private:
    int width;
    int heigth;
    std::vector<std::vector<char>> field;
    
    
    void DrawField();
    void DrawWalls();
    void DrawApple(Apple& apple);
    void DrawSnake(Snake& snake);
};