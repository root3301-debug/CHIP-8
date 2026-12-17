#include "memory.hpp"
#include "errors.hpp"


RAM::reference RAM::operator[](std::size_t i)
{
    return ram[i];
}

void RAM::reset() noexcept
{
    std::fill(std::begin(ram) + 0x200, std::end(ram) , 0);
}

bool RAM::operator==(const RAM& other) const noexcept { return ram == other.ram; }
bool RAM::operator!=(const RAM& other) const noexcept { return !(ram == other.ram); }

std::uint16_t Stack::pop_back()
{
    if(SP == 0) { throw underflow_error(); }

    --SP;
    return stack[ SP ];
}
void Stack::reset() noexcept
{
    stack.fill(0);
    SP = 0;
}

Stack::reference Stack::push_back( Stack::const_reference address )
{
    if( SP == stack.size() ) { throw overflow_error() ; }

    return stack[ SP++ ] = address;
}

std::uint16_t Stack::getSP() noexcept { return SP ; }
void Stack::setSP(std::uint16_t sp) noexcept { SP = sp; }

bool Stack::operator==(const Stack& other) const noexcept { return stack == other.stack ; }
bool Stack::operator!=(const Stack& other) const noexcept { return !(stack == other.stack); }

RAM& memory::getRAM() noexcept { return ram; }
Stack& memory::getStack() noexcept { return stack; }
bool memory::operator==(const memory& other) const noexcept { return ((ram == other.ram) && (stack == other.stack)) ;}
bool memory::operator!=(const memory& other) const noexcept { return !((ram == other.ram) && (stack == other.stack)) ;}

void memory::reset() noexcept
{
    ram.reset();
    stack.reset();
}
