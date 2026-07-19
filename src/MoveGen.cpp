#include "MoveGen.h"

namespace MoveGen {

static void addIfLegalSquare(const Board& board, Color side, int fr, int fc,
                              int tr, int tc, std::vector<Move>& out) {
    if (!board.inBounds(tr, tc)) return;
    Piece target = board.at(tr, tc);
    if (target.color == side) return; // can't capture own piece
    Move m{fr, fc, tr, tc, !target.isEmpty(), false};
    out.push_back(m);
}

static void genKing(const Board& board, Color side, int r, int c, std::vector<Move>& out) {
    for (int dr = -1; dr <= 1; ++dr)
        for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0) continue;
            addIfLegalSquare(board, side, r, c, r + dr, c + dc, out);
        }
}

static void genKnight(const Board& board, Color side, int r, int c, std::vector<Move>& out) {
    static const int off[8][2] = {{1,2},{2,1},{-1,2},{-2,1},{1,-2},{2,-1},{-1,-2},{-2,-1}};
    for (auto& o : off) addIfLegalSquare(board, side, r, c, r + o[0], c + o[1], out);
}

static void genRook(const Board& board, Color side, int r, int c, std::vector<Move>& out) {
    static const int dir[4][2] = {{1,0},{-1,0},{0,1},{0,-1}};
    for (auto& d : dir) {
        int nr = r + d[0], nc = c + d[1];
        while (board.inBounds(nr, nc)) {
            Piece target = board.at(nr, nc);
            if (target.isEmpty()) {
                out.push_back({r, c, nr, nc, false, false});
            } else {
                if (target.color != side) out.push_back({r, c, nr, nc, true, false});
                break; // blocked either way
            }
            nr += d[0]; nc += d[1];
        }
    }
}

static void genPawn(const Board& board, Color side, int r, int c, std::vector<Move>& out) {
    int dir      = (side == Color::WHITE) ? 1 : -1;
    int startRow = (side == Color::WHITE) ? 1 : 6;
    int backRank = (side == Color::WHITE) ? BOARD_SIZE - 1 : 0;

    // one step forward
    int nr = r + dir;
    if (board.inBounds(nr, c) && board.at(nr, c).isEmpty()) {
        bool promo = (nr == backRank);
        out.push_back({r, c, nr, c, false, promo});
        // two steps forward from starting rank
        if (r == startRow) {
            int nr2 = r + 2 * dir;
            if (board.at(nr2, c).isEmpty())
                out.push_back({r, c, nr2, c, false, false});
        }
    }
    // diagonal captures
    for (int dc = -1; dc <= 1; dc += 2) {
        int nc = c + dc;
        if (!board.inBounds(nr, nc)) continue;
        Piece target = board.at(nr, nc);
        if (!target.isEmpty() && target.color != side) {
            bool promo = (nr == backRank);
            out.push_back({r, c, nr, nc, true, promo});
        }
    }
}

std::vector<Move> pseudoLegalMoves(const Board& board, Color side) {
    std::vector<Move> moves;
    for (int r = 0; r < BOARD_SIZE; ++r) {
        for (int c = 0; c < BOARD_SIZE; ++c) {
            Piece p = board.at(r, c);
            if (p.color != side) continue;
            switch (p.type) {
                case PieceType::KING:   genKing(board, side, r, c, moves);   break;
                case PieceType::ROOK:   genRook(board, side, r, c, moves);   break;
                case PieceType::KNIGHT: genKnight(board, side, r, c, moves); break;
                case PieceType::PAWN:   genPawn(board, side, r, c, moves);   break;
                default: break;
            }
        }
    }
    return moves;
}

std::vector<Move> legalMoves(Board& board, Color side) {
    std::vector<Move> legal;
    for (const Move& m : pseudoLegalMoves(board, side)) {
        PieceType originalType = board.at(m.fromRow, m.fromCol).type;
        Piece captured = board.makeMove(m);
        if (!board.isKingInCheck(side)) legal.push_back(m);
        board.unmakeMove(m, captured, m.isPromotion, originalType);
    }
    return legal;
}

} // namespace MoveGen
