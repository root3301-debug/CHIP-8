#pragma once

enum class instruction
{
    clear, jmp , add , mov , ld_i, display, call, ret,

    skipEQ , skipREGeq , skipREGneq , skipNEQ,

    set , binOR, binAND, binXOR, addREG ,

    sub , subREV ,shiftR , shiftL,

    jmpOFFSET, rand, skipKEYpressed , skipKEYreleased ,

    getDT, setDT ,setST , addTOindx, getKEY,

    loadFONT , storeBCD , storeREGS , loadREGS
};

