#pragma once

#include "memory.hpp"
#include "cpu.hpp"
#include "display.hpp"
#include "keyboard.hpp"

#include <fstream>

class chip8
{
    memory mem;
    CPU cpu;
    display disp;
    keyboard keys;

public:
    chip8() = default;
    ~chip8() = default;

    bool loadROM(std::string const&);
    void loop(std::size_t);
    void reset() noexcept;

    display& getDisp() noexcept;
    memory& getMem() noexcept;
    keyboard& getKeyboard() noexcept;
    CPU& getCPU() noexcept;

    void updateTimers() noexcept;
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
