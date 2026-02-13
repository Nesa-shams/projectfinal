#ifndef BOARD_H
#define BOARD_H

#include <vector>
#include <memory>

class Piece;  // forward declaration

class Board {
private:
    std::vector<std::vector<std::unique_ptr<Piece>>> cells_;

public:
    Board();

    Piece* at(int r, int c) const;
    std::unique_ptr<Piece>& ref(int r, int c);
    void clear();
    bool isClearLine(int sr, int sc, int dr, int dc) const;
};

#endif