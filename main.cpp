#include "chip8.hpp"
#include "window.hpp"

int main(int argc , char* argv[])
{
    QApplication a(argc , argv);
    chip8 ch8;

    window w(ch8);
    w.show();

    return a.exec();
}
