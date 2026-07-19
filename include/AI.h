#pragma once
#include "Board.h"
#include "MoveGen.h"

namespace AI {

// Static evaluation of the position from White's perspective
// (positive = good for White, negative = good for Black).
int evaluate(Board& board);

// Finds the best move for `side` searching `depth` plies ahead using
// minimax with alpha-beta pruning. Returns true if a move was found
// (false if `side` has no legal moves - checkmate or stalemate).
bool findBestMove(Board& board, Color side, int depth, Move& outMove);

} // namespace AI
