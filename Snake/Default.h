#pragma once
#include <utility>

typedef std::pair<int, int> Position;

constexpr int FIELD_HEIGTH = 20;
constexpr int FIELD_WIDTH = 30;

constexpr char VERTICAL_WALLS = '|';
constexpr char HORIZONTAL_WALLS = '-';
constexpr char APPLE_CHAR = '@';
constexpr char SNAKE_CHAR = 'O';
constexpr char EMPTY_CHAR = ' ';

constexpr char KEY_UP = 'W';
constexpr char KEY_DOWN = 'S';
constexpr char KEY_LEFT = 'A';
constexpr char KEY_RIGHT = 'D';

constexpr int FRAME_DELAY_MS = 200;
constexpr int KEY_HANDLER_DELAY_MS = 16;

constexpr int WINNING_SIZE = ((FIELD_WIDTH - 2) * (FIELD_HEIGTH - 2));

enum Direction { UP, DOWN, LEFT, RIGHT };



void ClearCursor();
void ClearConsole();