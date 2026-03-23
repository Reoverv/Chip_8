#include <iostream>

#include "src/Chip8.h"

int main() {

    Chip8 chip8;
    //chip8.LoadRom("../testRoms/1-chip8-logo.ch8");
    std::cout << "\n";
    std::cout << chip8.randByte;
    return 0;
}