#pragma once

#include <cstddef>
#include <array>

class pixel
{

    bool is : 1 = false;
public:
    bool check() const noexcept;
    void setIs(bool) noexcept;

};

class display
{
    std::array<std::array<pixel , 64> , 32> disp = {};
public:
    std::array<std::array<pixel , 64> , 32>& getDisp() noexcept;

    void clear() noexcept;
    void print(); // could be usefull for debug
};
