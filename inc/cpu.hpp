#pragma once

#include <array>
#include <cstdint>

#include "memory.hpp"
#include "instruction.hpp"
#include "display.hpp"
#include "keyboard.hpp"


class CPU
{
    std::array<std::uint8_t , 16> regs = {};
    //V0 - VF
    std::uint16_t PC = START;   // IP - instruction pointer
    std::uint16_t I = 0;        // data register ( address )

    std::uint8_t DT; // Delay Timer
    std::uint8_t ST; // Sound Timer

    std::uint16_t opcode = {};
public:
    void fetch(RAM&);
    instruction decode();
    void execute(instruction, display&, RAM&, Stack&, keyboard&);
};
