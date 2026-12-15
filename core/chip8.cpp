#include "chip8.hpp"

bool chip8::loadROM(std::string const& path)
{

    std::ifstream file(path, std::ios::binary | std::ios::ate );
    // need to check is it ROM file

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

void chip8::loop()
{
    for(int i = 0 ; i < 1000 ; ++i)
    {
        cpu.fetch(mem.getRAM());
        cpu.execute(cpu.decode(), disp , mem.getRAM(), mem.getStack(), keys);
    }
    disp.print();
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
