#pragma once
#include "Board.h"
#include <vector>

namespace MoveGen {

// All pseudo-legal moves for `side` (does not yet check if own king is left in check)
std::vector<Move> pseudoLegalMoves(const Board& board, Color side);

// All fully legal moves for `side` (pseudo-legal moves that don't leave own king in check)
std::vector<Move> legalMoves(Board& board, Color side);

} // namespace MoveGen
