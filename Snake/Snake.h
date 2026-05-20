#pragma once
#include <deque>
#include <utility>

#include "Default.h" 

class Snake
{
public:
    Snake();
    void InitSnake(int x, int y);
    std::deque<Position> GetSnake();
    Direction GetDirection();
    Position GetNextHeadPosition();
    void SetDirection(Direction newDirection);
    void setSnake(std::deque<Position> snake);
    void MoveSnake();
    void GrowSnake();  
    std::deque<Position> ResetSnake();
private:
    std::deque<Position> snake;
    Direction direction;
};