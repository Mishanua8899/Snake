#pragma once
#include <iostream>
#include <thread>

#include "Default.h" 
#include "Snake.h"
#include "Apple.h"
#include "Field.h"

class Game
{
public:
    Game();
    ~Game();
    void StartHandleKeyDownThread();
    void StopHandleKeyDownThread();
    void InitGame();
private:
    Apple apple;
    Snake snake;
    Field field;
    bool ifLost;
    bool ifWin;
    std::atomic<bool> changeDirection;
    std::thread keyHandlerThread;
    std::atomic<bool> keyHandlerRunning;
    Direction HandleKeyDown();
    void UpdateGame();
    void ResetGame();
    bool IsWallCollision();
    bool IsSnakeCollision();
    bool IsAppleEaten();
    bool IsWin();
};