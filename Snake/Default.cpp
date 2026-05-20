#include <iostream>

#include "Default.h"


void ClearCursor() {
    std::cout << "\x1B[?25l";
}

void ClearConsole() {
    std::cout << "\x1b[H";
}