#pragma once

#include <QWidget>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QTimer>
#include <QFileDialog>
#include <QKeyEvent>
#include <QMainWindow>

#include "screen.hpp"
#include "chip8.hpp"
#include "keyboard.hpp"

class window : public QWidget
{
    QPushButton* load;
    QPushButton* start;
    QPushButton* restart;
    QPushButton* exit;

    screenWidget screen;
    chip8& emulator;
    QTimer timer;

    std::string romPath;

    window() = default;

    void handleKey(int key, bool state)
    {

        switch ( key )
        {
        case Qt::Key_1:
            emulator.getKeyboard().setKey(0x1, state);
            break;

        case Qt::Key_2:
            emulator.getKeyboard().setKey(0x2, state);
            break;

        case Qt::Key_3:
            emulator.getKeyboard().setKey(0x3, state);
            break;

        case Qt::Key_4:
            emulator.getKeyboard().setKey(0xC, state);
            break;

        case Qt::Key_Q:
            emulator.getKeyboard().setKey(0x4, state);
            break;

        case Qt::Key_W:
            emulator.getKeyboard().setKey(0x5, state);
            break;

        case Qt::Key_E:
            emulator.getKeyboard().setKey(0x6, state);
            break;

        case Qt::Key_R:
            emulator.getKeyboard().setKey(0xD, state);
            break;

        case Qt::Key_A:
            emulator.getKeyboard().setKey(0x7, state);
            break;

        case Qt::Key_S:
            emulator.getKeyboard().setKey(0x8, state);
            break;

        case Qt::Key_D:
            emulator.getKeyboard().setKey(0x9, state);
            break;

        case Qt::Key_F:
            emulator.getKeyboard().setKey(0xE, state);
            break;

        case Qt::Key_Z:
            emulator.getKeyboard().setKey(0xA, state);
            break;

        case Qt::Key_X:
            emulator.getKeyboard().setKey(0x0, state);
            break;

        case Qt::Key_C:
            emulator.getKeyboard().setKey(0xB, state);
            break;

        case Qt::Key_V:
            emulator.getKeyboard().setKey(0xF, state);
            break;

        }
    }

private slots:
    void loadROM()
    {
        QString filename = QFileDialog::getOpenFileName(this, tr("Open File") ,
                                                        "C:\\Users\\Sasha\\Desktop\\project\\CHIP-8\\tests" ,
                                                        tr("ch8 (*.ch8)")) ;

        if( filename.isEmpty() ) return ;
        timer.stop();
        emulator.reset();

        if( emulator.loadROM(  filename.toStdString() ) )
        {
            start->setEnabled(true);
            restart->setEnabled(true);

            romPath = filename.toStdString();
            screen.update();
        }
    }
    void startEmulation()
    {
        timer.start(16);
        setFocus();
    }
    void restartEmulation()
    {
        timer.stop();

        emulator.reset();
        if( !emulator.loadROM(romPath) ) return;

        screen.update();
        timer.start(16);
    }
    void tick()
    {
        emulator.loop(10);
        emulator.updateTimers();
        screen.update();
    }

public:
    explicit window(chip8& ch8) : screen( ch8.getDisp() ) , emulator(ch8)
    {
        setWindowTitle("CHIP-8 Emulator");
        setFixedSize(1024, 756);

        load = new QPushButton("load" , this);
        start = new QPushButton("start" , this);
        restart = new QPushButton("restart" , this);
        exit = new QPushButton("exit" , this);

        restart->connect(restart , &QPushButton::clicked , this , &window::restartEmulation );
        start->connect(start , &QPushButton::clicked , this , &window::startEmulation );
        exit->connect(exit , &QPushButton::clicked , this , &QWidget::close );
        load->connect(load , &QPushButton::clicked , this , &window::loadROM);

        start->setEnabled(false);
        restart->setEnabled(false);

        setFocusPolicy(Qt::StrongFocus);

        load->setFocusPolicy(Qt::NoFocus);
        start->setFocusPolicy(Qt::NoFocus);
        restart->setFocusPolicy(Qt::NoFocus);
        exit->setFocusPolicy(Qt::NoFocus);


        timer.connect( &timer , &QTimer::timeout , this, &window::tick );

        QVBoxLayout* mainLayout = new QVBoxLayout(this);
        QHBoxLayout* buttonsLayout = new QHBoxLayout();
        buttonsLayout->addWidget(load);
        buttonsLayout->addWidget(start);
        buttonsLayout->addWidget(restart);
        buttonsLayout->addWidget(exit);

        mainLayout->addLayout( buttonsLayout );
        mainLayout->addWidget( &screen, 0 , Qt::AlignCenter );

    }
    void paintEvent(QPaintEvent* event) override
    {
        QPainter p(this);
        QColor color("1C1E24");
        p.fillRect(0 , 0 , 1024 , 756 , color );
    }

    void keyPressEvent(QKeyEvent* event) override
    {
        if(event->isAutoRepeat()) return;


        handleKey( event->key() , true);
    }
    void keyReleaseEvent(QKeyEvent* event) override
    {
        if(event->isAutoRepeat()) return;

        handleKey( event->key() , false);
    }

};

#include <QDateTime>
#include <QLineEdit>
#include <QInputDialog>
#include <fstream>

class application : public QApplication
{
    QString userLogin = "root";
    QDateTime start ;
    QDateTime finish ;

    QString login;
public:
    ~application() override
    {
        finish = QDateTime::currentDateTime();

        std::ofstream file("log.txt" , std::ios::app );

        if(!file.is_open()) return;

        file << "LOGIN:" ;
        file << userLogin.toStdString() << '\n';
        file << "START TIME:";
        file << start.toString("dd.MM.yyyy HH:mm:ss").toStdString() << '\n';
        file << "FINISH TIME:";
        file << finish.toString("dd.MM.yyyy HH:mm:ss").toStdString() << '\n';
    }
    application(int& argc , char* argv[]) : QApplication(argc , argv) , start(QDateTime::currentDateTime())
    {
        bool ok = false;

        login = QInputDialog::getText(nullptr, "Authorization" , "Enter your login:" , QLineEdit::Normal, "" , &ok);

    }
    std::string getLogin() const noexcept { return login.toStdString(); } // just to check
};
