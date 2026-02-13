#include "game.h"
#include "pieces.h"
#include <fstream>
#include <cctype>
#include <algorithm>

#define RESET       "\033[0m"
#define WHITE_PIECE "\033[97m"
#define BLACK_PIECE "\033[30m"
#define WHITE_SQUARE "\033[48;5;255m"
#define BLACK_SQUARE "\033[48;5;240m"

// پیاده‌سازی متدهای Board
Board::Board() {
    cells_.resize(8);
    for (auto& r : cells_) r.resize(8);
}

Piece* Board::at(int r, int c) const { return cells_[r][c].get(); }
std::unique_ptr<Piece>& Board::ref(int r, int c) { return cells_[r][c]; }

void Board::clear() {
    for (auto& row : cells_)
        for (auto& cell : row)
            cell.reset();
}

bool Board::isClearLine(int sr, int sc, int dr, int dc) const {
    int rStep = (dr > sr) - (dr < sr);
    int cStep = (dc > sc) - (dc < sc);
    int r = sr + rStep, c = sc + cStep;
    while (r != dr || c != dc) {
        if (cells_[r][c]) return false;
        r += rStep; c += cStep;
    }
    return true;
}

// پیاده‌سازی حرکت مهره‌ها
bool Pawn::isValidMove(int sr, int sc, int dr, int dc, const Board& b) const {
    int dir = white_ ? -1 : 1;
    if (sc == dc && dr - sr == dir && !b.at(dr, dc)) return true;
    if (sc == dc && dr - sr == 2*dir && !moved_ && !b.at(sr+dir,sc) && !b.at(dr,dc)) return true;
    if (std::abs(dc-sc)==1 && dr-sr==dir && b.at(dr,dc) && b.at(dr,dc)->isWhite() != white_) return true;
    return false;
}

bool King::isValidMove(int sr, int sc, int dr, int dc, const Board&) const {
    return std::abs(dr-sr) <= 1 && std::abs(dc-sc) <= 1;
}

bool Knight::isValidMove(int sr, int sc, int dr, int dc, const Board& b) const {
    int r = std::abs(dr-sr), c = std::abs(dc-sc);
    return (!b.at(dr,dc) || b.at(dr,dc)->isWhite() != white_) &&
           ((r==2 && c==1) || (r==1 && c==2));
}

bool Rook::isValidMove(int sr, int sc, int dr, int dc, const Board& b) const {
    return (sr==dr || sc==dc) && b.isClearLine(sr,sc,dr,dc) &&
           (!b.at(dr,dc) || b.at(dr,dc)->isWhite() != white_);
}

bool Bishop::isValidMove(int sr, int sc, int dr, int dc, const Board& b) const {
    return std::abs(dr-sr)==std::abs(dc-sc) && b.isClearLine(sr,sc,dr,dc) &&
           (!b.at(dr,dc) || b.at(dr,dc)->isWhite() != white_);
}

bool Queen::isValidMove(int sr, int sc, int dr, int dc, const Board& b) const {
    bool s = (sr==dr || sc==dc);
    bool d = (std::abs(dr-sr)==std::abs(dc-sc));
    return (s || d) && b.isClearLine(sr,sc,dr,dc) &&
           (!b.at(dr,dc) || b.at(dr,dc)->isWhite() != white_);
}

bool SuperPawn::isValidMove(int,int,int,int,const Board&) const { return true; }
bool ArmoredQueen::isValidMove(int,int,int,int,const Board&) const { return true; }
bool Spy::isValidMove(int,int,int,int,const Board&) const { return true; }
bool Joker::isValidMove(int,int,int,int,const Board&) const { return true; }

// ------------------ ChessGame ------------------

void ChessGame::start() {
    // setup اولیه صفحه
    board_.clear();

    // Black back row
    board_.ref(0,0) = std::make_unique<Rook>(false);
    board_.ref(0,1) = std::make_unique<Knight>(false);
    board_.ref(0,2) = std::make_unique<Bishop>(false);
    board_.ref(0,3) = std::make_unique<Queen>(false);
    board_.ref(0,4) = std::make_unique<King>(false);
    board_.ref(0,5) = std::make_unique<Bishop>(false);
    board_.ref(0,6) = std::make_unique<Knight>(false);
    board_.ref(0,7) = std::make_unique<Rook>(false);

    // Black pawns + special
    board_.ref(1,0) = std::make_unique<Pawn>(false);
    board_.ref(1,1) = std::make_unique<SuperPawn>(false);
    board_.ref(1,2) = std::make_unique<Pawn>(false);
    board_.ref(1,3) = std::make_unique<Pawn>(false);
    board_.ref(1,4) = std::make_unique<Joker>(false);
    board_.ref(1,5) = std::make_unique<Pawn>(false);
    board_.ref(1,6) = std::make_unique<ArmoredQueen>(false);
    board_.ref(1,7) = std::make_unique<Pawn>(false);

    // White back row
    board_.ref(7,0) = std::make_unique<Rook>(true);
    board_.ref(7,1) = std::make_unique<Knight>(true);
    board_.ref(7,2) = std::make_unique<Bishop>(true);
    board_.ref(7,3) = std::make_unique<Queen>(true);
    board_.ref(7,4) = std::make_unique<King>(true);
    board_.ref(7,5) = std::make_unique<Bishop>(true);
    board_.ref(7,6) = std::make_unique<Knight>(true);
    board_.ref(7,7) = std::make_unique<Rook>(true);

    // White pawns + special
    board_.ref(6,0) = std::make_unique<Pawn>(true);
    board_.ref(6,1) = std::make_unique<SuperPawn>(true);
    board_.ref(6,2) = std::make_unique<Pawn>(true);
    board_.ref(6,3) = std::make_unique<Pawn>(true);
    board_.ref(6,4) = std::make_unique<Joker>(true);
    board_.ref(6,5) = std::make_unique<Pawn>(true);
    board_.ref(6,6) = std::make_unique<ArmoredQueen>(true);
    board_.ref(6,7) = std::make_unique<Pawn>(true);

    whiteTurn_ = true;

    // حلقه اصلی بازی
    while (true) {
        displayBoard();
        std::cout << (whiteTurn_ ? "WHITE" : "BLACK")
                  << " move (a2 a4 | save x | load x | quit)\n> ";

        std::string input;
        std::getline(std::cin, input);

        if (input == "quit") break;

        if (input.rfind("save ", 0) == 0) {
            std::string f = input.substr(5);
            if (f.empty()) { std::cout << "Filename missing.\n"; continue; }
            if (!save(f)) std::cout << "Save failed.\n";
            else std::cout << "Game saved.\n";
        }
        else if (input.rfind("load ", 0) == 0) {
            std::string f = input.substr(5);
            if (f.empty()) { std::cout << "Filename missing.\n"; continue; }
            if (!load(f)) std::cout << "Load failed.\n";
            else std::cout << "Game loaded.\n";
        }
        else if (input.size() >= 5) {
            std::string from = input.substr(0, 2);
            std::string to   = input.substr(3, 2);
            std::transform(from.begin(), from.end(), from.begin(), ::tolower);
            std::transform(to.begin(),   to.end(),   to.begin(),   ::tolower);

            if (!movePiece(from, to))
                std::cout << "Illegal move\n";
        }
        else {
            std::cout << "Bad input.\n";
        }
    }
}

void ChessGame::displayBoard() const {
    std::cout << " a b c d e f g h\n";
    for (int i = 0; i < 8; ++i) {
        std::cout << 8 - i << " ";
        for (int j = 0; j < 8; ++j) {
            std::cout << ((i + j) % 2 ? BLACK_SQUARE : WHITE_SQUARE);
            if (board_.at(i, j)) {
                char sym = board_.at(i, j)->symbol();
                if (!board_.at(i, j)->isWhite()) sym = std::tolower(sym);
                std::cout << (board_.at(i, j)->isWhite() ? WHITE_PIECE : BLACK_PIECE) << sym;
            } else {
                std::cout << " ";
            }
            std::cout << " " << RESET;
        }
        std::cout << " " << 8 - i << "\n";
    }
    std::cout << " a b c d e f g h\n";
}

bool ChessGame::parseSquare(const std::string& s, int& r, int& c) const {
    if (s.size() != 2) return false;
    c = std::tolower(s[0]) - 'a';
    r = 8 - (s[1] - '0');
    return c >= 0 && c < 8 && r >= 0 && r < 8;
}

bool ChessGame::movePiece(std::string from, std::string to) {
    from.erase(std::remove(from.begin(), from.end(), ' '), from.end());
    to.erase(std::remove(to.begin(), to.end(), ' '), to.end());

    int sr, sc, dr, dc;
    if (!parseSquare(from, sr, sc) || !parseSquare(to, dr, dc)) return false;

    auto* piece = board_.at(sr, sc);
    if (!piece) return false;
    if (piece->isWhite() != whiteTurn_) return false;
    if (!piece->isValidMove(sr, sc, dr, dc, board_)) return false;

    board_.ref(dr, dc) = std::move(board_.ref(sr, sc));
    board_.ref(dr, dc)->setMoved(true);
    whiteTurn_ = !whiteTurn_;
    return true;
}

bool ChessGame::save(const std::string& fn) const {
    std::ofstream f(fn, std::ios::binary);
    if (!f) return false;

    for (int i = 0; i < 8; ++i)
        for (int j = 0; j < 8; ++j) {
            char c = '.';
            if (board_.at(i, j)) {
                c = board_.at(i, j)->symbol();
                if (!board_.at(i, j)->isWhite()) c = std::tolower(c);
            }
            f.write(&c, 1);
        }
    return true;
}

bool ChessGame::load(const std::string& fn) {
    std::ifstream f(fn, std::ios::binary);
    if (!f) return false;

    board_.clear();

    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            char c;
            f.read(&c, 1);
            if (c == '.') continue;

            bool w = std::isupper(c);
            char u = std::toupper(c);

            if      (u == 'P') board_.ref(i,j) = std::make_unique<Pawn>(w);
            else if (u == 'R') board_.ref(i,j) = std::make_unique<Rook>(w);
            else if (u == 'N') board_.ref(i,j) = std::make_unique<Knight>(w);
            else if (u == 'B') board_.ref(i,j) = std::make_unique<Bishop>(w);
            else if (u == 'Q') board_.ref(i,j) = std::make_unique<Queen>(w);
            else if (u == 'K') board_.ref(i,j) = std::make_unique<King>(w);
            else if (u == 'S') board_.ref(i,j) = std::make_unique<SuperPawn>(w);
            else if (u == 'J') board_.ref(i,j) = std::make_unique<ArmoredQueen>(w);
            else if (u == '?') board_.ref(i,j) = std::make_unique<Joker>(w);
            else if (u == 's') board_.ref(i,j) = std::make_unique<Spy>(w);
        }
    }
    return true;
}