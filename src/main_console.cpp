#include "Board.h"
#include "MoveGen.h"
#include "AI.h"
#include <iostream>
#include <sstream>

// Parses "e2e4"-style algebraic input into a Move (validated against the
// engine's legal move list so illegal input is safely rejected).
static bool parseUserMove(const std::string& text, const std::vector<Move>& legal, Move& out) {
    if (text.size() != 4) return false;
    int fc = text[0] - 'a', fr = text[1] - '1';
    int tc = text[2] - 'a', tr = text[3] - '1';
    for (const Move& m : legal) {
        if (m.fromRow == fr && m.fromCol == fc && m.toRow == tr && m.toCol == tc) {
            out = m;
            return true;
        }
    }
    return false;
}

int main(int argc, char** argv) {
    int searchDepth = 4; // ply depth for the AI - override with: ./mini_chess_console 6
    if (argc > 1) searchDepth = std::atoi(argv[1]);

    Board board;
    std::cout << "MiniChess - King, Rook, Knight, 2 Pawns per side\n";
    std::cout << "You are White. Enter moves like: d2d4   (AI search depth = " << searchDepth << ")\n\n";

    while (true) {
        board.print();
        auto whiteLegal = MoveGen::legalMoves(board, Color::WHITE);

        if (whiteLegal.empty()) {
            std::cout << (board.isKingInCheck(Color::WHITE) ? "Checkmate - Black wins!\n"
                                                              : "Stalemate - draw.\n");
            break;
        }
        if (board.isKingInCheck(Color::WHITE)) std::cout << "(White is in check)\n";

        std::cout << "Your move: ";
        std::string input;
        if (!(std::cin >> input)) break;
        if (input == "quit") break;

        Move userMove;
        if (!parseUserMove(input, whiteLegal, userMove)) {
            std::cout << "Illegal move, try again.\n";
            continue;
        }
        board.makeMove(userMove);

        auto blackLegal = MoveGen::legalMoves(board, Color::BLACK);
        if (blackLegal.empty()) {
            board.print();
            std::cout << (board.isKingInCheck(Color::BLACK) ? "Checkmate - White wins!\n"
                                                              : "Stalemate - draw.\n");
            break;
        }

        Move aiMove;
        if (AI::findBestMove(board, Color::BLACK, searchDepth, aiMove)) {
            board.makeMove(aiMove);
            std::cout << "AI plays: " << aiMove.toAlgebraic() << "\n\n";
        }
    }
    return 0;
}
