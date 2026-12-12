#include "display.hpp"

#include <iostream>

bool pixel::check() const noexcept { return is ; }
void pixel::setIs(bool need) noexcept { is = need ;}

std::array<std::array<pixel , 64> , 32>& display::getDisp() noexcept
{
    return disp;
}

void display::clear() noexcept
{
    disp = {};
}

void display::print()
{
    for(std::size_t i = 0 ; i < 32 ; ++i)
    {
        for(std::size_t j = 0 ; j < 64 ; ++j)
        {
            if(disp[i][j].check())
            {
                std::cout << "##";
            }
            else
            {
                std::cout << "  ";
            }
        }
        std::cout << "\n";
    }
}
