#include <windows.h>
#include <limits>
#include <climits>
#include <string>

#include "Game.h"
#include "Field.h"
#include "Apple.h"
#include "Snake.h"

Game::Game() 
{
    this->changeDirection = false;
    this->keyHandlerRunning = false;
    this->ifLost = false;
    this->ifWin = false;
}

Game::~Game()
{
    this->keyHandlerRunning = false;
    StopHandleKeyDownThread();
}

void Game::ResetGame()
{
    StopHandleKeyDownThread();

    this->changeDirection = false;
    this->keyHandlerRunning = false;
    this->ifLost = false;
    this->ifWin = false;

    snake.setSnake(snake.ResetSnake());      
    field.ClearField();
    apple.GenerateRandomPosition();
}

Direction Game::HandleKeyDown()
{
    if (GetAsyncKeyState(KEY_UP) & 0x8000)
    {
        if (snake.GetDirection()  != DOWN)
        {
            return UP;
        }
    }
    else if (GetAsyncKeyState(KEY_DOWN) & 0x8000)
    {
        if (snake.GetDirection()   != UP) 
        {
            return DOWN;
        }
    }
    else if (GetAsyncKeyState(KEY_LEFT) & 0x8000)
    {
        if (snake.GetDirection()  != RIGHT)
        {
            return LEFT;
        }
    }
    else if (GetAsyncKeyState(KEY_RIGHT) & 0x8000)
    {
        if (snake.GetDirection()  != LEFT)
        {
            return RIGHT;
        }
    }

    return snake.GetDirection();
}

void Game::StartHandleKeyDownThread()
{
    keyHandlerRunning.store(true, std::memory_order_relaxed);
    keyHandlerThread = std::thread([this]()
        {
            while (keyHandlerRunning.load(std::memory_order_relaxed))
            {
                if (snake.GetDirection() != HandleKeyDown() && changeDirection.load(std::memory_order_relaxed)) 
                {
                    changeDirection.store(false, std::memory_order_relaxed);
                    Direction newDirection = HandleKeyDown();
                    snake.SetDirection(newDirection);
                    Sleep(KEY_HANDLER_DELAY_MS);
                }
            }
        });
}

void Game::StopHandleKeyDownThread() 
{
    keyHandlerRunning.store(false, std::memory_order_relaxed);
    if (keyHandlerThread.joinable())
    {
        keyHandlerThread.join();
    }
}

bool Game::IsWallCollision() 
{
    auto head = snake.GetSnake().front();
    int headX = head.first;
    int headY = head.second;

    return headX <= 0 || headX >= FIELD_WIDTH - 1 || headY <= 0 || headY >= FIELD_HEIGTH - 1;
}

bool Game::IsSnakeCollision()
{
    auto head = snake.GetSnake().front();
    int headX = head.first;
    int headY = head.second;

    for (int i = 1; i < snake.GetSnake().size(); i++)
    {
        if (snake.GetSnake()[i].first == headX && snake.GetSnake()[i].second == headY) 
        {
            return true;
        }
    }

    return false;
}

bool Game::IsAppleEaten()
{
    auto head = snake.GetSnake().front();
    int headX = head.first;
    int headY = head.second;

    if (headX == apple.GetX() && headY == apple.GetY()) {
        return true;
    }

    return false;
}

bool Game::IsWin()
{
    return snake.GetSnake().size() >= WINNING_SIZE;
}

void Game::UpdateGame() 
{
    snake.MoveSnake();
    if (IsWallCollision() || IsSnakeCollision())
    {
        ifLost = true;
    }

    if (IsWin()) 
    {
        ifWin = true;
    }

    if (IsAppleEaten())
    {
        snake.GrowSnake();
        apple.GenerateRandomPosition();
    }

    changeDirection.store(true, std::memory_order_relaxed);
}

void Game::InitGame()
{
    while (true)
    {
        ResetGame();
        ClearCursor();
        StartHandleKeyDownThread();
        field.RenderField(snake, apple);
        while (!ifLost && !ifWin)
        {
            UpdateGame();
            field.RenderField(snake, apple);
        }
        ifWin ? std::cout << "YOU WIN" << '\n' << "TOTAL SIZE: " << snake.GetSnake().size() << std::endl :
            std::cout << "YOU LOSE" << '\n' << "TOTAL SIZE: " << snake.GetSnake().size() << std::endl;

        QUIT_OR_RETRY:
        std::string userResponse;
        std::cin.clear(); 
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
        std::cout << "You want to retry? [y, n]";

        std::getline(std::cin, userResponse);

        if (userResponse == "y")
        {
            continue;
        }
        else if(userResponse == "n")
        {
            break;
        }
        else
        {
            goto QUIT_OR_RETRY;
        }

    }
    system("pause");
}