#pragma once

#include <cstddef>
#include <array>

struct pixel
{
    bool is : 1;
};

class display
{
    std::array<std::array<pixel , 64> , 32> disp = {};
public:

    void clear() noexcept
    {
        disp = { false };
    }
};
