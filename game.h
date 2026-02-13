#ifndef GAME_H
#define GAME_H

#include "board.h"
#include <string>
#include <iostream>

class ChessGame {
private:
    Board board_;
    bool whiteTurn_ = true;

public:
    void start();          // تابع اصلی که بازی را راه می‌اندازد
};

#endif