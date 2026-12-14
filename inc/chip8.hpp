#pragma once

#include "memory.hpp"
#include "cpu.hpp"
#include "display.hpp"

#include <fstream>

class chip8
{
    memory mem;
    CPU cpu;
    display disp;

    std::uint8_t DT; // Delay Timer
    std::uint8_t ST; // Sound Timer

public:
    chip8() = default;
    ~chip8() = default;

    bool loadROM(std::string const&);
    void loop();
};

class RAII
{
    char* buff = nullptr;
    std::streampos size ;
public:
    RAII() = delete;
    RAII& operator=(const RAII&) = delete;
    RAII(const RAII&) = delete;

    RAII(std::streampos);
    ~RAII();

    char* getBuff() noexcept;
    char& operator[](std::streampos);
};
