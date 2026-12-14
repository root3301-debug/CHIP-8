#include "cpu.hpp"
#include "errors.hpp"
#include "display.hpp"

void CPU::fetch(RAM& ram)
{
    opcode = ram[PC] << 8;
    opcode |= ram[PC + 1];

    PC += 2;
}

void CPU::execute(instruction instr, display& screen, RAM& ram)
{
    switch( instr )
    {
    case instruction::clear:
    {
        screen.clear();
        break;
    }

    case instruction::ret:
    {

        break;
    }
    case instruction::jmp:
    {
        PC = (opcode & 0x0FFF);
        break;
    }
    case instruction::mov:
    {
        std::uint8_t value = (opcode & 0x00FF);
        std::uint8_t reg = (opcode & 0x0F00) >> 8;

        regs[reg] = value;
        break;
    }
    case instruction::add:
    {
        std::uint8_t value = (opcode & 0x00FF);
        std::uint8_t reg = (opcode & 0x0F00) >> 8;

        regs[reg] += value;
        break;
    }
    case instruction::ld_i:
    {
        I = (opcode & 0x0FFF);
        break;
    }
    case instruction::display: // DXYN
    {
        std::uint8_t startX = regs[ (opcode & 0x0F00) >> 8 ] % 64;
        std::uint8_t y = regs[ (opcode & 0x00F0) >> 4 ] % 32;
        regs[0xF] = 0;

        std::uint8_t N = opcode & 0x000F ;
        for(std::uint8_t i = 0 ; i < N ; ++i)
        {
            std::uint8_t x = startX;
            std::uint8_t sprite = ram[I + i];
            for(std::uint8_t j = 0 ; j < 8 ; ++j)
            {
                if(x == 64) break;

                std::uint8_t biteS = ( sprite >> ( 7 - j ) ) & 0b00000001;
                std::uint8_t biteP = screen.getDisp()[y][x].check();

                screen.getDisp()[y][x].setIs(biteS ^ biteP);

                if(biteS && biteP)
                {
                    regs[0xF] = 1;
                }

                ++x;
            }
            if(y == 32 - 1 ) break;
            ++y;
        }
        break;
    }

    }
}

instruction CPU::decode()
{
    std::uint16_t const Fbyte = opcode & 0xF000;

    switch(Fbyte)
    {
    case 0x0000:
    {
        switch( opcode )
        {
        case 0x00E0:
            return instruction::clear;

        case 0x00EE:
            return instruction::ret;
        }
        break;
    }
    case 0x1000:
        return instruction::jmp;

    case 0x2000:
        return instruction::call;

    case 0x3000:
        return instruction::skipEQ;

    case 0x4000:
        return instruction::skipNEQ;

    case 0x5000:
        return instruction::skipREGeq;

    case 0x6000:
        return instruction::mov;

    case 0x7000:
        return instruction::add;

    case 0x8000:
    {
        switch( opcode & 0x000F )
        {
        case 0x0000:
            return instruction::set ;

        case 0x0001:
            return instruction::binOR ;

        case 0x0002:
            return instruction::binAND ;

        case 0x0003:
            return instruction::binXOR ;

        case 0x0004:
            return instruction::addREG;

        case 0x0005:
            return instruction::sub;

        case 0x0006:
            return instruction::shiftR;

        case 0x0007:
            return instruction::subREV;

        case 0x000E:
            return instruction::shiftL;
        }
        break;
    }

    case 0x9000:
        return instruction::skipREGneq;

    case 0xA000:
        return instruction::ld_i;

    case 0xB000:
        return instruction::jmpOFFSET;

    case 0xC000:
        return instruction::rand;

    case 0xD000:
        return instruction::display;

    case 0xE000:
    {
        switch( opcode & 0xF0FF )
        {
        case 0xE09E:
            return instruction::skipKEYpressed;

        case 0xE0A1:
            return instruction::skipKEYreleased;
        }
        break;
    }
    case 0xF000:
    {
        switch( opcode & 0x00FF )
        {
        case 0x0007:
            return instruction::getDT;

        case 0x0015:
            return instruction::setDT;

        case 0x0018:
            return instruction::setST;

        case 0x001E:
            return instruction::addTOindx;

        case 0x000A:
            return instruction::getKEY;

        case 0x0029:
            return instruction::loadFONT;

        case 0x0033:
            return instruction::storeBCD;

        case 0x0055:
            return instruction::storeREGS;

        case 0x0065:
            return instruction::loadREGS;
        }
        break;
    }

    }
    throw unknown_opcode();
}
