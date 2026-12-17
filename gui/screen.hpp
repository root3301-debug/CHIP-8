#pragma once

#include <QWidget>
#include <QPaintEvent>
#include <QPainter>
#include <QRect>
#include <QColor>
#include <QApplication>

#include "display.hpp"

class screenWidget : public QWidget
{
    display& screen;

    screenWidget() = default;
public:
    void paintEvent(QPaintEvent* event) override
    {
        QPainter p(this);
        p.fillRect(0 , 0 , 960 , 480 , Qt::black);

        for(std::size_t y = 0 ; y < 32 ; ++y)
        {
            for(std::size_t x = 0 ; x < 64 ; ++x)
            {
                if( screen.getDisp()[y][x].check() )
                {
                    p.fillRect(x * 15 , y * 15 , 15 , 15 , Qt::white);

                }
            }
        }

    }

    explicit screenWidget(display& disp) : screen(disp)
    {
        setFixedSize( {960 , 480} );
    }
};
