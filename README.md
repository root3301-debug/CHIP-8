# CHIP-8

![Language](https://img.shields.io/badge/C%2B%2B-20-blue)
![Build](https://img.shields.io/badge/build-CMake-green)
![License](https://img.shields.io/badge/license-MIT-blue)

# Description

A CHIP-8 emulator written in C++.

This is my first project in the world of emulation. It's just a MVP without GUI. I will finish it in time.
I started this project to explore computer architecture, instruction decoding, memory management and 
low-level programming.

## Features
- Fetch-decode-execute cycle
- 4 KB of memory
- 16 general-purpose 8-bit registers
- 64x32 monochrome display
- ROM loading
- Sprite rendering using XOR

## Architecture

The emulator consists of several main components:

- CPU - instruction fetching, decoding and execution.
- RAM - program and data storage.
- Display - sprite rendering and framebuffer management.

## Demo

IBM Logo ROM running in the terminal:

<p align="center">
    <img src="assets/ibm-logo.png" width="600">
</p>

## Building
```bash
git clone https://github.com/root3301-debug/CHIP-8.git
cd CHIP-8

cmake -S . -B build
cmake --build build
```

## References
[Guide to make CHIP-8](https://tobiasvl.github.io/blog/write-a-chip-8-emulator/)
[CHIP-8 - Wikipedia](https://en.wikipedia.org/wiki/CHIP-8)

## License
This project is licensed under the MIT License.
