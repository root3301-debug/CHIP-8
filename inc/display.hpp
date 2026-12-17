#pragma once

#include "interface.hpp"

#include <cstddef>
#include <array>
#include <iostream>

class pixel : public device
{

    bool is : 1 = false;
public:
    bool check() const noexcept;
    void setIs(bool) noexcept;

    bool operator==(const pixel&) const noexcept;
    bool operator!=(const pixel&) const noexcept;

    void reset() noexcept override;

    friend std::ostream& operator<<(std::ostream& ,const pixel&);
};

class display : public device
{
    std::array<std::array<pixel , 64> , 32> disp = {};
public:
    std::array<std::array<pixel , 64> , 32>& getDisp() noexcept;

    void reset() noexcept override;

    void clear() noexcept;
    void print(std::ostream& os = std::cout) const; // could be usefull for debug

    bool operator==(const display&) const noexcept;
    bool operator!=(const display&) const noexcept;

    friend std::ostream& operator<<(std::ostream& ,const display&);
};
