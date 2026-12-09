#include "cpu.hpp"
#include "errors.hpp"

void CPU::fetch(RAM& ram)
{
    opcode = ram[PC] << 8;
    opcode |= ram[PC + 1];

    PC += 2;
}

instruction CPU::decode(std::uint16_t opcode)
{
    std::uint16_t const Fbyte = opcode & 0xF000;

    switch(Fbyte)
    {
    case 0x0000:
    {
        switch( opcode )
        {
        case 0x00E0:
            return instruction::clear;
        case 0x00EE:
            return instruction::ret;
        default:
            return instruction::oldSYS;
        }
    }
    case 0x1000:
        return instruction::jmp;

    case 0x6000:
        return instruction::mov;

    case 0x7000:
        return instruction::add;

    case 0xA000:
        return instruction::ld_i;

    case 0xD000:
        return instruction::draw;

    }
    throw unknown_opcode();
}
