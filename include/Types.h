#pragma once
#include <vector>
#include <string>

// ----------------------------------------------------------------------
// MiniChess piece set: 1 King, 1 Rook, 1 Knight, 2 Pawns per side
// ----------------------------------------------------------------------

enum class PieceType { NONE, KING, ROOK, KNIGHT, PAWN };
enum class Color     { NONE, WHITE, BLACK };

struct Piece {
    PieceType type  = PieceType::NONE;
    Color     color = Color::NONE;

    bool isEmpty() const { return type == PieceType::NONE; }
};

struct Move {
    int fromRow, fromCol;
    int toRow,   toCol;
    bool isCapture   = false;
    bool isPromotion = false; // pawn reaching back rank -> promotes to Rook

    std::string toAlgebraic() const {
        auto sq = [](int r, int c) {
            std::string s;
            s += char('a' + c);
            s += char('1' + r);
            return s;
        };
        return sq(fromRow, fromCol) + sq(toRow, toCol);
    }
};

constexpr int BOARD_SIZE = 8;

// Material weights used by the evaluation function (in "centipawns")
constexpr int VAL_KING   = 20000;
constexpr int VAL_ROOK   = 500;
constexpr int VAL_KNIGHT = 300;
constexpr int VAL_PAWN   = 100;
