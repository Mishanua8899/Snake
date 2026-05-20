#include <windows.h>
#include <vector>
#include <iostream>

#include "Field.h"
#include "Snake.h"
#include "Apple.h"
#include "Default.h"


Field::Field()
{
    this->width = FIELD_WIDTH;
    this->heigth = FIELD_HEIGTH;
    field.resize(heigth, std::vector<char>(width, ' '));
}



void Field::RenderField(Snake& snake, Apple& apple)
{
    ClearField();
    DrawWalls();
    DrawApple(apple);
    DrawSnake(snake);
    DrawField();
}

void Field::ClearField()
{
    for (int y = 0; y < heigth; y++) 
    {
        for (int x = 0; x < width; x++)
        {
            field[y][x] = EMPTY_CHAR;
        }
    }
}

void Field::DrawWalls() 
{
    for (int x = 0; x < width; x++)
    {
        field[0][x] = HORIZONTAL_WALLS;
        field[heigth - 1][x] = HORIZONTAL_WALLS;
    }

    for (int y = 0; y < heigth; y++)
    {
        field[y][0] = VERTICAL_WALLS;
        field[y][width - 1] = VERTICAL_WALLS;
    }
}

void Field::DrawApple(Apple& apple) 
{
    int appleX = apple.GetX();
    int appleY = apple.GetY();
    field[appleY][appleX] = APPLE_CHAR;
}

void Field::DrawSnake(Snake& snake) 
{
    for (int i = 0; i < snake.GetSnake().size(); i++) 
    {
        int bodyUnitX = snake.GetSnake()[i].first;
        int bodyUnitY = snake.GetSnake()[i].second;
        field[bodyUnitY][bodyUnitX] = SNAKE_CHAR;
    }
}

void Field::DrawField()
{
    ClearConsole();
    for (int y = 0; y < heigth; y++)
    {
        for (int x = 0; x < width; x++)
        {
            std::cout << field[y][x];
        }
        std::cout << std::endl;
    }
    Sleep(FRAME_DELAY_MS);
}