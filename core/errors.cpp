#include "errors.hpp"


const char* overflow_error::what() const noexcept { return msg; }
const char* underflow_error::what() const noexcept { return msg; }
const char* unknown_opcode::what() const noexcept { return msg; }
