#pragma once

#include <array>
#include <cstdint>

#define START 0X200

class Stack
{
    using reference = std::uint16_t&;
    using const_reference = const std::uint16_t&;

    std::array<std::uint16_t , 16> stack = {};
    std::uint16_t SP = 0;

public:
    Stack() = default;
    ~Stack() = default;

    reference pop_back();
    reference push_back(const_reference);
};


class RAM
{
    using reference = std::uint8_t& ;

    std::array<std::uint8_t, 4096> ram = {};
public:
    reference operator[](std::size_t);

    RAM() = default;
    ~RAM() = default;
};

class memory
{
    RAM ram ;
    Stack stack;
public:
    memory() = default;
    ~memory() = default;
};

