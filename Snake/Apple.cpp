#include "Default.h"
#include "Apple.h"

Apple::Apple() : engine(device()), distX(1, FIELD_WIDTH - 2), distY(1, FIELD_HEIGTH - 2)
{
    GenerateRandomPosition();
}

int Apple::GetX()
{
    return position.first;
}

int Apple::GetY()
{
    return position.second;
}

void Apple::GenerateRandomPosition()
{
    position.first = distX(engine);
    position.second = distY(engine);
}