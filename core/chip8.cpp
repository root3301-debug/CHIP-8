#include "chip8.hpp"

#include <fstream>

bool chip8::loadROM(std::string const& path)
{
    std::ifstream file(path, std::ios::binary | std::ios::ate );

    if(!file.is_open()) return false;

    std::streampos size = file.tellg();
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
