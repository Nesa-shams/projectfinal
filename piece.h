#ifndef PIECE_H
#define PIECE_H

#include <memory>
#include "board.h"   // چون isValidMove به Board نیاز دارد

class Piece {
protected:
    char symbol_;
    bool white_;
    bool moved_ = false;

public:
    Piece(char s, bool w) : symbol_(s), white_(w) {}
    virtual ~Piece() = default;

    char symbol() const { return symbol_; }
    bool isWhite() const { return white_; }
    bool moved() const { return moved_; }
    void setMoved(bool v) { moved_ = v; }

    virtual bool isValidMove(int sr, int sc, int dr, int dc, const Board& b) const = 0;
};

#endif