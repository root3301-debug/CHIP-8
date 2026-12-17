#pragma once

#include "interface.hpp"

// 1 2 3 4
// Q W E R
// A S D F
// Z X C V


#include <array>

class keyboard : public device
{
    std::array<bool , 16> keys =
    {

    };
public:
    bool operator[](std::size_t i) const noexcept;
    void setKey(std::size_t , bool) noexcept;

    void reset() noexcept override;

    bool operator==(const keyboard&) const noexcept;
    bool operator!=(const keyboard&) const noexcept;
};
