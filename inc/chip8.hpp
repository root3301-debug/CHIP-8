#pragma once

#include "memory.hpp"
#include "cpu.hpp"

class chip8
{
    memory mem;
    CPU cpu;

    std::uint8_t DT; // Delay Timer
    std::uint8_t ST; // Sound Timer

public:

    chip8() = default;
    ~chip8() = default;

    bool loadROM(std::string const&);
};

