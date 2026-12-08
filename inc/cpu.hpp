#pragma once

#include <array>
#include <cstdint>

#define START 0x200

class CPU
{
    std::array<std::uint8_t , 16> regs = {};
    //V0 - VF
    std::uint16_t PC = START;   // IP - instruction pointer
    std::uint16_t I = 0;        // address register
};
