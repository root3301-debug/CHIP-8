#include "keyboard.hpp"

bool keyboard::operator[](std::size_t i) const noexcept { return keys[i]; }

void keyboard::setKey(std::size_t i , bool state) noexcept { keys[i] = state; }
