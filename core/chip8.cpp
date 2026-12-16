#include "chip8.hpp"

bool chip8::loadROM(std::string const& path)
{

    std::ifstream file(path, std::ios::binary | std::ios::ate );

    if(!file.is_open()) return false;

    std::streampos size = file.tellg();

    if(size == -1) return false;
    if(4096 < START + size) return false;

    RAII buff(size);


    file.seekg(0, std::ios::beg );
    file.read(buff.getBuff() , size);
    file.close();

    for(std::size_t i = 0 ; i < static_cast<std::size_t>(size) ; ++i)
    {
        mem.getRAM()[START + i] = buff[i];
    }

    return true;
}

void chip8::loop(std::size_t cycles)
{
    for(std::size_t i = 0 ; i < cycles ; ++i)
    {
        cpu.fetch(mem.getRAM());
        cpu.execute(cpu.decode(), disp , mem.getRAM(), mem.getStack(), keys);
    }
    // disp.print();
}
display& chip8::getDisp() noexcept { return disp; }
memory& chip8::getMem() noexcept { return mem; }
CPU& chip8::getCPU() noexcept { return cpu ; }
keyboard& chip8::getKeyboard() noexcept { return keys; }

void chip8::updateTimers() noexcept
{
    if( cpu.getDT() > 0 )
    {
        cpu.setDT( cpu.getDT() - 1);
    }
    if( cpu.getST() > 0 )
    {
        cpu.setST( cpu.getST() - 1);
    }
}

void chip8::reset() noexcept
{
    cpu.getREGS() = {};
    cpu.setI(0);
    cpu.setPC( START );
    cpu.setDT(0);
    cpu.setST(0);
    cpu.setOPCODE(0);

    mem.getStack() = {};
    mem.getStack().setSP(0);
    mem.getRAM() = {};

    keys = {};

    disp.clear();
}
RAII::RAII(std::streampos size_) : buff(new char[size_]) , size(size_)  {}

RAII::~RAII() { delete[] buff; }

char* RAII::getBuff() noexcept { return buff; }
char& RAII::operator[](std::streampos i)
{
    if(size > i && i >= 0)
    {
        return buff[i];
    }
    throw std::out_of_range("char& operator[] i >= size");
}
