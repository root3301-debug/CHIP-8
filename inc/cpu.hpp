#pragma once

#include <array>
#include <cstdint>

#include "memory.hpp"
#include "instruction.hpp"

#define START 0x200

class CPU
{
    std::array<std::uint8_t , 16> regs = {};
    //V0 - VF
    std::uint16_t PC = START;   // IP - instruction pointer
    std::uint16_t I = 0;        // address register

    std::uint16_t opcode ;
public:
    void fetch(RAM&);
    instruction decode(std::uint16_t);
};
