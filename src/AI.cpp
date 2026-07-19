#include "AI.h"
#include <algorithm>
#include <limits>

namespace AI {

static int pieceValue(PieceType t) {
    switch (t) {
        case PieceType::KING:   return VAL_KING;
        case PieceType::ROOK:   return VAL_ROOK;
        case PieceType::KNIGHT: return VAL_KNIGHT;
        case PieceType::PAWN:   return VAL_PAWN;
        default: return 0;
    }
}

// Small centre-control bonus so the AI doesn't play "randomly" among
// equal-material moves - pieces near the centre of the board score higher.
static int positionalBonus(PieceType t, int row, int col) {
    if (t == PieceType::KING) return 0; // king safety handled separately
    double distFromCenter = std::abs(row - 3.5) + std::abs(col - 3.5);
    return static_cast<int>((7.0 - distFromCenter) * 2.0);
}

int evaluate(Board& board) {
    int score = 0;
    for (int r = 0; r < BOARD_SIZE; ++r) {
        for (int c = 0; c < BOARD_SIZE; ++c) {
            Piece p = board.at(r, c);
            if (p.isEmpty()) continue;
            int value = pieceValue(p.type) + positionalBonus(p.type, r, c);
            score += (p.color == Color::WHITE) ? value : -value;
        }
    }
    // Mobility: side with more legal moves available gets a small bonus.
    // (Uses pseudo-legal counts to stay fast - good enough as a heuristic.)
    int whiteMobility = (int)MoveGen::pseudoLegalMoves(board, Color::WHITE).size();
    int blackMobility = (int)MoveGen::pseudoLegalMoves(board, Color::BLACK).size();
    score += (whiteMobility - blackMobility) * 2;

    // King safety: being in check is penalised for the side in check.
    if (board.isKingInCheck(Color::WHITE)) score -= 50;
    if (board.isKingInCheck(Color::BLACK)) score += 50;

    return score;
}

static int minimax(Board& board, int depth, int alpha, int beta, bool maximizing) {
    Color side = maximizing ? Color::WHITE : Color::BLACK;
    std::vector<Move> moves = MoveGen::legalMoves(board, side);

    if (moves.empty()) {
        // No legal moves: checkmate (very bad/good) or stalemate (neutral)
        if (board.isKingInCheck(side))
            return maximizing ? -100000 + (10 - depth) : 100000 - (10 - depth);
        return 0; // stalemate
    }
    if (depth == 0) return evaluate(board);

    if (maximizing) {
        int best = std::numeric_limits<int>::min();
        for (const Move& m : moves) {
            PieceType originalType = board.at(m.fromRow, m.fromCol).type;
            Piece captured = board.makeMove(m);
            int val = minimax(board, depth - 1, alpha, beta, false);
            board.unmakeMove(m, captured, m.isPromotion, originalType);
            best = std::max(best, val);
            alpha = std::max(alpha, val);
            if (beta <= alpha) break; // beta cut-off: prune remaining siblings
        }
        return best;
    } else {
        int best = std::numeric_limits<int>::max();
        for (const Move& m : moves) {
            PieceType originalType = board.at(m.fromRow, m.fromCol).type;
            Piece captured = board.makeMove(m);
            int val = minimax(board, depth - 1, alpha, beta, true);
            board.unmakeMove(m, captured, m.isPromotion, originalType);
            best = std::min(best, val);
            beta = std::min(beta, val);
            if (beta <= alpha) break; // alpha cut-off: prune remaining siblings
        }
        return best;
    }
}

bool findBestMove(Board& board, Color side, int depth, Move& outMove) {
    std::vector<Move> moves = MoveGen::legalMoves(board, side);
    if (moves.empty()) return false;

    bool maximizing = (side == Color::WHITE);
    int bestScore = maximizing ? std::numeric_limits<int>::min() : std::numeric_limits<int>::max();
    int alpha = std::numeric_limits<int>::min();
    int beta  = std::numeric_limits<int>::max();

    for (const Move& m : moves) {
        PieceType originalType = board.at(m.fromRow, m.fromCol).type;
        Piece captured = board.makeMove(m);
        int val = minimax(board, depth - 1, alpha, beta, !maximizing);
        board.unmakeMove(m, captured, m.isPromotion, originalType);

        if (maximizing ? (val > bestScore) : (val < bestScore)) {
            bestScore = val;
            outMove = m;
        }
        if (maximizing) alpha = std::max(alpha, bestScore);
        else            beta  = std::min(beta, bestScore);
    }
    return true;
}

} // namespace AI
