#include <iostream>

#include "Snake.h"
#include "Default.h"


Snake::Snake() 
{
    this->direction = LEFT;
    InitSnake(FIELD_WIDTH / 2, FIELD_HEIGTH / 2);
}

std::deque<Position> Snake::ResetSnake() {
    snake.clear();
    direction = LEFT;
    InitSnake(FIELD_WIDTH / 2, FIELD_HEIGTH / 2);
    return snake;
}

void Snake::setSnake(std::deque<Position> snake) {
    this->snake = snake;
}
 
std::deque<Position> Snake::GetSnake()
{
    return snake;
}

Direction Snake::GetDirection() 
{
    return direction;
}

void Snake::InitSnake(int x, int y)
{
    snake.push_back(std::make_pair(x, y));
    snake.push_back(std::make_pair(x + 1, y));
    snake.push_back(std::make_pair(x + 2, y));
}

void Snake::SetDirection(Direction newDirection)
{
    direction = newDirection;
}

std::pair<int, int> Snake::GetNextHeadPosition()
{
    auto head = snake.front();
    switch (direction)
    {
        case UP: head.second -= 1; break;
        case DOWN: head.second += 1; break;
        case LEFT: head.first -= 1; break;
        case RIGHT: head.first += 1; break;
    }
    return head;
}

void Snake::MoveSnake()
{
    auto newHead = GetNextHeadPosition();
    snake.push_front(newHead);
    snake.pop_back();
}

void Snake::GrowSnake() 
{
    auto newHead = GetNextHeadPosition();
    snake.push_front(newHead);
}