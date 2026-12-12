#include "chip8.hpp"

#include <fstream>

bool chip8::loadROM(std::string const& path)
{

    std::ifstream file(path, std::ios::binary | std::ios::ate );
    // need to check is it ROM file

    if(!file.is_open()) return false;

    std::streampos size = file.tellg();
    if(4096 < START + size) return false;

    char* buff = new char[size];

    file.seekg(0, std::ios::beg );
    file.read(buff , size);
    file.close();

    for(std::size_t i = 0 ; i < static_cast<std::size_t>(size) ; ++i)
    {
        mem.getRAM()[START + i] = buff[i];
    }

    delete[] buff;

    return true;
}

void chip8::loop()
{
    for(int i = 0 ; i < 1000 ; ++i)
    {
        cpu.fetch(mem.getRAM());
        cpu.execute(cpu.decode(), disp , mem.getRAM());
    }
    disp.print();
}
