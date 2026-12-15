#include "keyboard.hpp"

bool Keyboard::operator[](std::size_t i) const noexcept { return keys[i]; }
