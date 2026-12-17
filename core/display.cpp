#include "display.hpp"

#include <iostream>

bool pixel::check() const noexcept { return is ; }
void pixel::setIs(bool need) noexcept { is = need ;}

bool pixel::operator==(const pixel& other) const noexcept { return is == other.is ; }
void pixel::reset() noexcept { is = false; }

std::array<std::array<pixel , 64> , 32>& display::getDisp() noexcept
{
    return disp;
}

void display::clear() noexcept
{
    disp = {};
}

void display::reset() noexcept { clear() ; }

void display::print(std::ostream& os) const
{
    for(std::size_t i = 0 ; i < 32 ; ++i)
    {
        for(std::size_t j = 0 ; j < 64 ; ++j)
        {
            if(disp[i][j].check())
            {
                os << "##";
            }
            else
            {
                os << "  ";
            }
        }
        os << "\n";
    }
}

bool display::operator==(const display& other) const noexcept
{
    return disp == other.disp;
}
bool display::operator!=(const display& other) const noexcept
{
    return !(disp == other.disp);
}
#include <iostream>

std::ostream& operator<<(std::ostream& os , const pixel& px)
{
    os << "pixel is " << ( px.is ? "ON" : "OFF" )  ;
    os << '\n';

    return os;
}
std::ostream& operator<<(std::ostream& os,const display& screen)
{
    os << "\n" << "INFO ABOUT screen: \n";
    screen.print(os);

    return os;
}
