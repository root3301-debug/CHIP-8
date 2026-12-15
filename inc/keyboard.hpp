#pragma once

#include <array>

class Keyboard
{
    std::array<bool , 16> keys =
    {

    };
public:
    bool operator[](std::size_t i) const noexcept;
};
