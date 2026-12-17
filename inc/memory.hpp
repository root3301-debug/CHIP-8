#pragma once

#include "interface.hpp"

#include <array>
#include <cstdint>

#define START 0X200

class Stack : public device
{
    using reference = std::uint16_t&;
    using const_reference = const std::uint16_t&;

    std::array<std::uint16_t , 16> stack = {};
    std::uint16_t SP = 0;

public:
    Stack() = default;
    ~Stack() = default;

    std::uint16_t pop_back();
    reference push_back(const_reference);
    std::uint16_t getSP() noexcept;
    void setSP(std::uint16_t) noexcept;

    bool operator==(const Stack&) const noexcept;
    bool operator!=(const Stack&) const noexcept;

    void reset() noexcept override;
};


class RAM : public device
{
    using reference = std::uint8_t& ;

    std::array<std::uint8_t, 4096> ram =
    {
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
        0xF0, 0x80, 0xF0, 0x80, 0x80  // F
    };
public:
    reference operator[](std::size_t);

    RAM() = default;
    ~RAM() = default;

    bool operator==(const RAM&) const noexcept;
    bool operator!=(const RAM&) const noexcept;

    void reset() noexcept override;
};

class memory : public device
{
    RAM ram ;
    Stack stack;
public:
    memory() = default;
    ~memory() = default;

    RAM& getRAM()noexcept;
    Stack& getStack() noexcept;

    bool operator==(const memory&) const noexcept;
    bool operator!=(const memory&) const noexcept;

    void reset() noexcept override;
};

