//
// Created by remco on 28-01-2026.
//

#include "../src/Chip8.h"

#include <chrono>
#include <cstring>
#include <fstream>
#include <ios>
#include <iosfwd>
#include <iostream>


constexpr unsigned int START_ADRESS = 0x200;
constexpr unsigned int FONTSET_SIZE = 80;
constexpr unsigned int FONTSET_START_ADRESS = 0x50;

uint8_t fontset[FONTSET_SIZE] = {
    0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
    0x20, 0x60, 0x20, 0x20, 0x70, // 1
    0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
    0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
    0x90, 0x90, 0xF0, 0x10, 0x10, // 4
    0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
    0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
    0xF0, 0x10, 0x20, 0x40, 0x40, // 7
    0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
    0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
    0xF0, 0x90, 0xF0, 0x90, 0x90, // A
    0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
    0xF0, 0x80, 0x80, 0x80, 0xF0, // C
    0xE0, 0x90, 0x90, 0x90, 0xE0, // D
    0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
    0xF0, 0x80, 0xF0, 0x80, 0x80 // F
};

Chip8::Chip8() : randGen(std::chrono::system_clock::now().time_since_epoch().count()) {
    pc = START_ADRESS;

    randByte = std::uniform_int_distribution<uint8_t>(0, 255U);

    for (unsigned int i = 0; i < FONTSET_SIZE; i++) {
        memory[FONTSET_START_ADRESS + i] = fontset[i];
    }
}

void Chip8::LoadRom(char const *filename) {
    std::ifstream file(filename, std::ios::binary | std::ios::ate);

    if (file.is_open()) {
        // Getting file size. use tellg because the current read position is at the end because the ios::ate
        std::streampos size = file.tellg();
        char *buffer = new char[size];

        file.seekg(0, std::ios::beg);
        file.read(buffer, size);
        file.close();

        for (long i = 0; i < size; i++) {
            memory[START_ADRESS + i] = buffer[i];
            std::cout << buffer[i];
        }

        delete[] buffer;
    }
}

void Chip8::OP_00E0() {
    memset(video, 0, sizeof(video));
}

void Chip8::OP_00EE() {
    --sp;
    pc = stack[sp];
}

void Chip8::OP_1nnn() {
    uint16_t address = opcode & 0x0FFFu;

    sp = address;
}

void Chip8::OP_2nnn() {
    uint16_t address = opcode & 0x0FFFu;

    stack[sp] = pc;
    ++sp;
    pc = address;
}

void Chip8::OP_3xkk() {
    const uint8_t Vx = (opcode & 0x0F00) >> 8u;
    const uint8_t byte = (opcode & 0x00FF);

    if (registers[Vx] == byte) {
        pc += 2;
    }
}

void Chip8::OP_4xkk() {
    const uint8_t Vx = (opcode & 0x0F00) >> 8u;
    const uint8_t byte = (opcode & 0x00FF);

    if (registers[Vx] != byte) {
        pc += 2;
    }
}

void Chip8::OP_6xkk() {
    const uint8_t Vx = (opcode & 0x0F00) >> 8u;
    const uint8_t byte = (opcode & 0x00FF);

    registers[Vx] = byte;
}

void Chip8::OP_7xkk() {
    const uint8_t Vx = (opcode & 0x0F00) >> 8u;
    const uint8_t byte = (opcode & 0x00FF);

    registers[Vx] += byte;
}

void Chip8::OP_8xy0() {
    const uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    const uint8_t Vy = (opcode & 0x00F0u) >> 4u;

    registers[Vx] = registers[Vy];
}

void Chip8::OP_8xy1() {
    const uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    const uint8_t Vy = (opcode & 0x00F0u) >> 4u;

    registers[Vx] |= registers[Vy];
}

void Chip8::OP_8xy2() {
    const uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    const uint8_t Vy = (opcode & 0x00F0u) >> 4u;

    registers[Vx] &= registers[Vy];
}

void Chip8::OP_8xy3() {
    const uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    const uint8_t Vy = (opcode & 0x00F0u) >> 4u;

    registers[Vx] ^= registers[Vy];
}

void Chip8::OP_8xy4() {
    const uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    const uint8_t Vy = (opcode & 0x00F0u) >> 4u;

    const uint16_t sum = registers[Vx] + registers[Vy];

    if (sum > 255) {
        registers[0xF] = 1;
    }else {
        registers[0xF] = 0;
    }

    registers[Vx] = sum & 0xFFu;
}

void Chip8::OP_8xy5() {
    const uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    const uint8_t Vy = (opcode & 0x00F0u) >> 4u;

    if (registers[Vx] > registers[Vy]) {
        registers[0xF] = 1;
    }else {
        registers[0xF] = 0;
    }

    registers[Vx] -= registers[Vy];
}

void Chip8::OP_8xy6() {
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;

    registers[0xF] = (registers[Vx] & 0x1u);

    registers[Vx] >>= 1;
}