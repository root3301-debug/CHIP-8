#pragma once

// 1 2 3 4
// Q W E R
// A S D F
// Z X C V


#include <array>

class keyboard
{
    std::array<bool , 16> keys =
    {

    };
public:
    bool operator[](std::size_t i) const noexcept;
    void setKey(std::size_t , bool) noexcept;
};
