#pragma once

#include <array>
#include <cstdint>

#include "memory.hpp"
#include "instruction.hpp"
#include "display.hpp"
#include "keyboard.hpp"
#include "interface.hpp"


class CPU : public device
{
    std::array<std::uint8_t , 16> regs = {};
    //V0 - VF
    std::uint16_t PC = START ;   // IP - instruction pointer
    std::uint16_t I = 0;        // data register ( address )

    std::uint8_t DT; // Delay Timer
    std::uint8_t ST; // Sound Timer

    std::uint16_t opcode = {};

public:
    void fetch(RAM&);
    instruction decode();
    void execute(instruction, display&, RAM&, Stack&, keyboard&);

    const std::array<std::uint8_t , 16>& getREGS() const noexcept;
    std::array<std::uint8_t , 16>& getREGS() noexcept;

    void reset() noexcept override;

    void setPC(std::uint16_t) noexcept;
    void setI(std::uint16_t) noexcept;
    void setDT(std::uint8_t) noexcept;
    void setST(std::uint8_t) noexcept;
    void setOPCODE(std::uint16_t) noexcept;

    std::size_t getSize() const noexcept;

    const std::uint8_t getDT() const noexcept;
    const std::uint8_t getST() const noexcept;
    const std::uint16_t getPC() const noexcept;
    const std::uint16_t getI() const noexcept;

    bool operator==(const CPU&) const noexcept;
    bool operator!=(const CPU&) const noexcept;
    std::uint8_t& operator[](std::size_t) noexcept;

    friend std::ostream& operator<<(std::ostream& os , const CPU& );
};
