#include "cpu.hpp"

void CPU::fetch(RAM& ram)
{
    opcode = ram[PC] << 8;
    opcode |= ram[PC + 1];

    PC += 2;
}

instruction CPU::decode(std::uint16_t opcode)
{
    std::uint16_t Fbyte = opcode & 0xF00;

    switch(Fbyte)
    {
    case 0xX00:

    }
}
