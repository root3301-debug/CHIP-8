#include "memory.hpp"
#include "errors.hpp"


RAM::reference RAM::operator[](std::size_t i)
{
    return ram[i];
}

std::uint16_t Stack::pop_back()
{
    if(SP == 0) { throw underflow_error(); }

    --SP;
    return stack[ SP ];
}

Stack::reference Stack::push_back( Stack::const_reference address )
{
    if( SP == stack.size() ) { throw overflow_error() ; }

    return stack[ SP++ ] = address;
}

Stack& memory::getStack() noexcept { return stack; }

RAM& memory::getRAM() noexcept { return ram; }

