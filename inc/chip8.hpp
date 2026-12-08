#pragma once

#include "memory.hpp"
#include "cpu.hpp"

class chip8
{
    memory& mem;
    CPU& cpu;

public:

    chip8() = default;
    ~chip8() = default;

    bool loadROM(std::string const&);
};

