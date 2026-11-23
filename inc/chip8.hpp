#include <array>
#include <cstdint>

class chip8
{
    std::array<std::uint8_t , 4096> mem = {};
    std::array<std::uint8_t , 16> regs = {};
    // V0 - VF

    std::uint16_t PC = 0x200;   // IP - instruction pointer
    std::uint16_t I = 0;        // address register
};
