#ifndef PIECES_H
#define PIECES_H

#include "piece.h"
#include <cmath>

class Pawn : public Piece {
public:
    Pawn(bool w) : Piece('P', w) {}
    bool isValidMove(int sr, int sc, int dr, int dc, const Board& b) const override;
};

class King : public Piece {
public:
    King(bool w) : Piece('K', w) {}
    bool isValidMove(int sr, int sc, int dr, int dc, const Board& b) const override;
};

class Knight : public Piece {
public:
    Knight(bool w) : Piece('N', w) {}
    bool isValidMove(int sr, int sc, int dr, int dc, const Board& b) const override;
};

class Rook : public Piece {
public:
    Rook(bool w) : Piece('R', w) {}
    bool isValidMove(int sr, int sc, int dr, int dc, const Board& b) const override;
};

class Bishop : public Piece {
public:
    Bishop(bool w) : Piece('B', w) {}
    bool isValidMove(int sr, int sc, int dr, int dc, const Board& b) const override;
};

class Queen : public Piece {
public:
    Queen(bool w) : Piece('Q', w) {}
    bool isValidMove(int sr, int sc, int dr, int dc, const Board& b) const override;
};

// Special pieces
class SuperPawn : public Piece {
public:
    SuperPawn(bool w) : Piece('S', w) {}
    bool isValidMove(int sr, int sc, int dr, int dc, const Board& b) const override;
};

class ArmoredQueen : public Piece {
public:
    ArmoredQueen(bool w) : Piece('J', w) {}
    bool isValidMove(int sr, int sc, int dr, int dc, const Board& b) const override;
};

class Spy : public Piece {
public:
    Spy(bool w) : Piece('s', w) {}
    bool isValidMove(int sr, int sc, int dr, int dc, const Board& b) const override;
};

class Joker : public Piece {
public:
    Joker(bool w) : Piece('?', w) {}
    bool isValidMove(int sr, int sc, int dr, int dc, const Board& b) const override;
};

#endif