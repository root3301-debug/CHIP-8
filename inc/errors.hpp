#pragma once

#include <exception>

class stack_overflow : public std::exception
{
    const char* what() const noexcept override = 0 ;
};

class overflow_error : public stack_overflow
{
    const char* msg = "stack overflow\n";

public:
    virtual const char* what() const noexcept override;
};

class underflow_error : public stack_overflow
{
    const char* msg = "stack underflow\n";
public:
    virtual const char* what() const noexcept override;
};

class unknown_opcode : public std::exception
{
    const char* msg = "unknown comand\n";
public:
    virtual const char* what() const noexcept override;
};
