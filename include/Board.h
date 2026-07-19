#pragma once
#include "Types.h"
#include <array>

class Board {
public:
    Board();

    void reset();                       // set up the MiniChess starting position
    Piece at(int row, int col) const;
    void  setAt(int row, int col, Piece p);
    bool  inBounds(int row, int col) const;

    // Applies a move to the board (no legality check here - see MoveGen).
    // Returns the piece that was captured (NONE piece if no capture) so the
    // caller can unmake the move later (used heavily by the search).
    Piece makeMove(const Move& m);
    void  unmakeMove(const Move& m, Piece captured, bool wasPromotion, PieceType originalType);

    // Is the king of `side` currently attacked by the opponent?
    bool isKingInCheck(Color side) const;

    // Is square (row,col) attacked by any piece belonging to `attacker`?
    bool isSquareAttacked(int row, int col, Color attacker) const;

    void print() const; // simple ASCII board for the console UI

    Color sideToMove = Color::WHITE;

private:
    std::array<std::array<Piece, BOARD_SIZE>, BOARD_SIZE> grid;
};
