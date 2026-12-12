#include "memory.hpp"
#include "errors.hpp"


RAM::reference RAM::operator[](std::size_t i)
{
    return ram[i];
}

void Stack::pop_back()
{
    if(SP == 0) { throw underflow_error(); }
    --SP;
}

Stack::reference Stack::push_back( Stack::const_reference address )
{
    if( SP == stack.size() ) { throw overflow_error() ; }

    return stack[ SP++ ] = address;
}

Stack& memory::getStack() noexcept { return stack; }

RAM& memory::getRAM() noexcept { return ram; }

