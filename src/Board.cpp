#include "Board.h"
#include <iostream>

Board::Board() { reset(); }

void Board::reset() {
    for (auto& row : grid)
        for (auto& sq : row)
            sq = Piece{PieceType::NONE, Color::NONE};

    // White back rank (row 0): Rook-a1, Knight-b1, King-e1
    setAt(0, 0, {PieceType::ROOK,   Color::WHITE});
    setAt(0, 1, {PieceType::KNIGHT, Color::WHITE});
    setAt(0, 4, {PieceType::KING,   Color::WHITE});
    // White pawns (row 1): d2, f2
    setAt(1, 3, {PieceType::PAWN, Color::WHITE});
    setAt(1, 5, {PieceType::PAWN, Color::WHITE});

    // Black back rank (row 7): Rook-a8, Knight-b8, King-e8
    setAt(7, 0, {PieceType::ROOK,   Color::BLACK});
    setAt(7, 1, {PieceType::KNIGHT, Color::BLACK});
    setAt(7, 4, {PieceType::KING,   Color::BLACK});
    // Black pawns (row 6): d7, f7
    setAt(6, 3, {PieceType::PAWN, Color::BLACK});
    setAt(6, 5, {PieceType::PAWN, Color::BLACK});

    sideToMove = Color::WHITE;
}

Piece Board::at(int row, int col) const { return grid[row][col]; }
void  Board::setAt(int row, int col, Piece p) { grid[row][col] = p; }
bool  Board::inBounds(int row, int col) const {
    return row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE;
}

Piece Board::makeMove(const Move& m) {
    Piece moving   = grid[m.fromRow][m.fromCol];
    Piece captured = grid[m.toRow][m.toCol];

    if (m.isPromotion) moving.type = PieceType::ROOK; // only Rook promotion available

    grid[m.toRow][m.toCol]     = moving;
    grid[m.fromRow][m.fromCol] = Piece{};

    sideToMove = (sideToMove == Color::WHITE) ? Color::BLACK : Color::WHITE;
    return captured;
}

void Board::unmakeMove(const Move& m, Piece captured, bool wasPromotion, PieceType originalType) {
    Piece moved = grid[m.toRow][m.toCol];
    if (wasPromotion) moved.type = originalType; // restore pawn

    grid[m.fromRow][m.fromCol] = moved;
    grid[m.toRow][m.toCol]     = captured;

    sideToMove = (sideToMove == Color::WHITE) ? Color::BLACK : Color::WHITE;
}

bool Board::isSquareAttacked(int row, int col, Color attacker) const {
    // Knight attacks
    static const int kOff[8][2] = {{1,2},{2,1},{-1,2},{-2,1},{1,-2},{2,-1},{-1,-2},{-2,-1}};
    for (auto& o : kOff) {
        int r = row + o[0], c = col + o[1];
        if (inBounds(r, c)) {
            Piece p = grid[r][c];
            if (p.type == PieceType::KNIGHT && p.color == attacker) return true;
        }
    }
    // King attacks (adjacent squares)
    for (int dr = -1; dr <= 1; ++dr)
        for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0) continue;
            int r = row + dr, c = col + dc;
            if (inBounds(r, c)) {
                Piece p = grid[r][c];
                if (p.type == PieceType::KING && p.color == attacker) return true;
            }
        }
    // Rook attacks (sliding straight lines)
    static const int rDir[4][2] = {{1,0},{-1,0},{0,1},{0,-1}};
    for (auto& d : rDir) {
        int r = row + d[0], c = col + d[1];
        while (inBounds(r, c)) {
            Piece p = grid[r][c];
            if (!p.isEmpty()) {
                if (p.type == PieceType::ROOK && p.color == attacker) return true;
                break; // blocked by any piece
            }
            r += d[0]; c += d[1];
        }
    }
    // Pawn attacks (pawns attack diagonally forward relative to their own color)
    int pawnDir = (attacker == Color::WHITE) ? -1 : 1; // attacker's pawn sits `pawnDir` rows below target
    for (int dc = -1; dc <= 1; dc += 2) {
        int r = row + pawnDir, c = col + dc;
        if (inBounds(r, c)) {
            Piece p = grid[r][c];
            if (p.type == PieceType::PAWN && p.color == attacker) return true;
        }
    }
    return false;
}

bool Board::isKingInCheck(Color side) const {
    Color enemy = (side == Color::WHITE) ? Color::BLACK : Color::WHITE;
    for (int r = 0; r < BOARD_SIZE; ++r)
        for (int c = 0; c < BOARD_SIZE; ++c) {
            Piece p = grid[r][c];
            if (p.type == PieceType::KING && p.color == side)
                return isSquareAttacked(r, c, enemy);
        }
    return false; // king missing (shouldn't happen in a legal game)
}

void Board::print() const {
    const char* symbols[5] = {".", "K", "R", "N", "P"};
    for (int r = BOARD_SIZE - 1; r >= 0; --r) {
        std::cout << (r + 1) << " ";
        for (int c = 0; c < BOARD_SIZE; ++c) {
            Piece p = grid[r][c];
            std::string s = symbols[(int)p.type];
            if (p.color == Color::BLACK) {
                for (auto& ch : s) ch = tolower(ch);
            }
            std::cout << s << " ";
        }
        std::cout << "\n";
    }
    std::cout << "  a b c d e f g h\n";
}
