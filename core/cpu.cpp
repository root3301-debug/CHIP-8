#include "cpu.hpp"
#include "errors.hpp"
#include "display.hpp"

const std::array<std::uint8_t , 16>& CPU::getREGS() const noexcept { return regs ; }
std::array<std::uint8_t , 16>& CPU::getREGS() noexcept { return regs ; }
void CPU::setI(std::uint16_t i) noexcept { I = i ;}
void CPU::setPC(std::uint16_t pc) noexcept { PC = pc; }
void CPU::setDT(std::uint8_t dt) noexcept { DT = dt; }
void CPU::setST(std::uint8_t st) noexcept { ST = st; }
void CPU::setOPCODE(std::uint16_t opc) noexcept { opcode = opc; }

void CPU::reset() noexcept
{
    regs = {};
    PC = START;
    I = 0; DT = 0 ; ST = 0; opcode = {};
}

const std::uint16_t CPU::getPC() const noexcept { return PC; }
const std::uint16_t CPU::getI() const noexcept { return I; }

bool CPU::operator==(const CPU&) const noexcept { return true; }
bool CPU::operator!=(const CPU&) const noexcept { return false; }
std::uint8_t& CPU::operator[](std::size_t i) noexcept { return regs[i]; }

std::size_t CPU::getSize() const noexcept { return 16; }

const std::uint8_t CPU::getDT() const noexcept { return DT; }
const std::uint8_t CPU::getST() const noexcept { return ST; }

void CPU::fetch(RAM& ram)
{
    opcode = ram[PC] << 8;
    opcode |= ram[PC + 1];

    PC += 2;
}

void CPU::execute(instruction instr, display& screen, RAM& ram, Stack& stack, keyboard& keyboard)
{
    switch( instr )
    {
    case instruction::clear:
    {
        screen.clear();
        break;
    }
    case instruction::skipEQ:
    {
        if( regs[ (opcode & 0xF00) >> 8 ] == ( opcode & 0x0FF ) )
        {
            PC += 2;
        }

        break;
    }
    case instruction::skipREGeq:
    {

        if( regs[ (opcode & 0x0F00) >> 8 ]  == regs[ (opcode & 0x00F0) >> 4 ] )
        {
            PC += 2;
        }

        break;
    }
    case instruction::skipREGneq:
    {

        if( regs[ (opcode & 0x0F00) >> 8 ]  != regs[ (opcode & 0x00F0) >> 4] )
        {
            PC += 2;
        }

        break;
    }
    case instruction::skipNEQ:
    {
        if( regs[ (opcode & 0xF00) >> 8 ] != ( opcode & 0x0FF ) )
        {
            PC += 2;
        }

        break;
    }
    case instruction::set:
    {
        regs[ (opcode & 0x0F00) >> 8 ] = regs[ (opcode & 0x00F0) >> 4 ];

        break;
    }
    case instruction::binOR:
    {
        regs[ (opcode & 0x0F00) >> 8 ] |= regs[ (opcode & 0x00F0) >> 4 ];

        break;
    }
    case instruction::binAND:
    {
        regs[ (opcode & 0x0F00) >> 8 ] &= regs[ (opcode & 0x00F0) >> 4 ];

        break;
    }
    case instruction::binXOR:
    {
        regs[ (opcode & 0x0F00) >> 8 ] ^= regs[ (opcode & 0x00F0) >> 4 ];

        break;
    }
    case instruction::addREG:
    {
        std::uint8_t reg = (opcode & 0x0F00) >> 8 ;
        std::uint8_t value = regs[ (opcode & 0x00F0) >> 4 ];

        std::uint16_t sum = regs[reg] + value;
        regs[reg] = sum ;

        if(sum > 255)
        {
            regs[0xF] = 1;
        }
        else{
            regs[0xF] = 0;
        }

        break;
    }
    case instruction::sub:
    {
        bool flag = false;

        if( ( regs[ (opcode & 0x0F00 ) >> 8 ] >= regs[ (opcode & 0x00F0 ) >> 4 ] ) )
        {
            flag = true;
        }

        regs[ (opcode & 0x0F00 ) >> 8 ] -= regs[ (opcode & 0x00F0 ) >> 4 ];

        regs[0xF] = flag;

        break;
    }
    case instruction::subREV:
    {
        bool flag = false;

        if( ( regs[ (opcode & 0x0F00 ) >> 8 ] <= regs[ (opcode & 0x00F0 ) >> 4 ] ) )
        {
            flag = true;
        }

        regs[ (opcode & 0x0F00 ) >> 8 ] = regs[ (opcode & 0x00F0 ) >> 4 ] -
                regs[ (opcode & 0x0F00 ) >> 8 ];

        regs[0xF] = flag;

        break;
    }
    case instruction::shiftR:
    {
        regs[ (opcode & 0x0F00) >> 8 ] = regs[ (opcode & 0x00F0) >> 4 ];
        std::uint8_t carry = regs[(opcode & 0x0F00) >> 8] & 0b00000001;

        regs[ (opcode & 0x0F00) >> 8 ] >>= 1;
        carry ? regs[0xF] = 1 : regs[0xF] = 0 ;

        break;
    }
    case instruction::shiftL:
    {
        regs[ (opcode & 0x0F00) >> 8 ] = regs[ (opcode & 0x00F0) >> 4 ];
        std::uint8_t carry = regs[(opcode & 0x0F00) >> 8] & 0b10000000;

        regs[ (opcode & 0x0F00) >> 8 ] <<= 1;
        carry ? regs[0xF] = 1 : regs[0xF] = 0 ;

        break;
    }
    case instruction::jmpOFFSET:
    {
        PC = ( opcode & 0x0FFF ) ;
        PC += regs[0];

        break;
    }
    case instruction::rand:
    {
        regs[ (opcode & 0x0F00 ) >> 8] = (std::rand() % 256 ) & (opcode & 0x00FF ) ;

        break;
    }
    case instruction::skipKEYpressed: // 0xEX9E
    {
        if( keyboard[ regs[( opcode & 0x0F00 ) >> 8 ] ] )
        {
            PC += 2;
        }

        break;
    }
    case instruction::skipKEYreleased: // 0xEXA1
    {
        if( !(keyboard[ regs[( opcode & 0x0F00 ) >> 8 ] ]) )
        {
            PC += 2;
        }

        break;
    }
    case instruction::getDT:
    {
        regs[ (opcode & 0x0F00 ) >> 8 ] = DT;

        break;
    }
    case instruction::setDT:
    {
        DT = regs[ (opcode & 0x0F00 ) >> 8 ] ;

        break;
    }
    case instruction::setST:
    {
        ST = regs[ (opcode & 0x0F00 ) >> 8 ] ;

        break;
    }
    case instruction::addTOindx:
    {
        I += regs[ (opcode & 0x0F00) >> 8];

        break;
    }
    case instruction::getKEY: // FX0A
    // it stops executing instructions and waits for key input
    {
        bool press = false;
        PC -= 2;
        for(std::uint8_t i = 0 ; i < 16 ; ++i)
        {
           if( keyboard[i] )
            {
                regs[ (opcode & 0x0F00 ) >> 8] = i;
               press = true;
            }
           if(press)
            {
                PC += 2;
                break;
            }

        }

        break;
    }
    case instruction::loadFONT: // FX29
    {
        std::uint8_t symbol = regs[ (opcode & 0x0F00 ) >> 8 ] & 0x0F ;

        I = symbol * 5;
        break;
    }
    case instruction::storeBCD: // FX33
    {   
        std::uint8_t num = regs[ (opcode & 0x0F00 ) >> 8];
        ram[I] = num / 100 ;
        ram[I + 1] = ( num / 10 ) % 10;
        ram[I + 2] = num % 10;

        break;
    }
    case instruction::storeREGS: // FX55
    {
        std::uint8_t i = (opcode & 0x0F00) >> 8;
        for(std::uint8_t j = 0; j <= i ; ++j)
        {
            ram[I + j] = regs[j];
        }

        break;
    }
    case instruction::loadREGS: // FX65
    {
        std::uint8_t i = (opcode & 0x0F00) >> 8;
        for(std::uint8_t j = 0; j <= i ; ++j)
        {
            regs[j] = ram[I + j];
        }

        break;
    }
    case instruction::ret: // 0x00EE
    {
        PC = stack.pop_back();
        break;
    }
    case instruction::call: // 0x2NNN
    {
        stack.push_back( PC );
        PC = (opcode & 0x0FFF);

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

#include <iostream>
std::ostream& operator<<(std::ostream& os , const CPU& cpu)
{
    os << "INFO ABOUT CPU :" << "DT: " << cpu.getDT() << "," << "ST: " << cpu.getST() ;

    os << "\n" << "INFO ABOUT CPU.regs: \n";
    for(std::size_t i = 0 ; i < cpu.getSize() ; ++i)
    {
        os << "V" << std::hex << i << " is " << cpu.getREGS()[i] ;
    }
    os << "PC: " << cpu.getPC() << ", " << "I: " << cpu.getI() ;

    return os;
}
