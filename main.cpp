#include "chip8.hpp"

#include <string>

int main()
{

    chip8 ch8;
    std::string path = "C:\\Downloads\\2-ibm-logo.ch8";

    if(!ch8.loadROM(path)) return 1;

    ch8.loop();
}
