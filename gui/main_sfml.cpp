// Graphical front-end for MiniChess built with SFML.
// This decouples rendering entirely from the game/AI logic in src/ + include/ -
// the GUI only ever calls Board / MoveGen / AI, never touches piece rules itself.
//
// Build (needs SFML 2.5+ installed - see README.md "GUI build" section):
//   g++ -std=c++17 -O2 -Iinclude gui/main_sfml.cpp src/Board.cpp src/MoveGen.cpp src/AI.cpp \
//       -lsfml-graphics -lsfml-window -lsfml-system -o mini_chess_gui

#include "Board.h"
#include "MoveGen.h"
#include "AI.h"
#include <SFML/Graphics.hpp>
#include <optional>

constexpr int SQUARE = 80;                 // pixel size of one board square
constexpr int WINDOW_SIZE = SQUARE * BOARD_SIZE;
const int AI_DEPTH = 4;

static sf::Color LIGHT(238, 216, 192);
static sf::Color DARK(160, 120, 90);
static sf::Color HILITE(246, 246, 105, 180);

// row 0 = rank 1 (bottom of a real chess board) -> flip when drawing so White sits at the bottom
static int screenRow(int boardRow) { return BOARD_SIZE - 1 - boardRow; }

static char pieceLetter(PieceType t) {
    switch (t) {
        case PieceType::KING:   return 'K';
        case PieceType::ROOK:   return 'R';
        case PieceType::KNIGHT: return 'N';
        case PieceType::PAWN:   return 'P';
        default: return '?';
    }
}

int main() {
    sf::RenderWindow window(sf::VideoMode(WINDOW_SIZE, WINDOW_SIZE), "MiniChess - K/R/N + 2 Pawns");
    window.setFramerateLimit(60);

    sf::Font font;
    // Any system TTF works here - DejaVuSans is present on most Linux distros.
    if (!font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf")) {
        // Fall back silently - board still renders, just without piece letters.
    }

    Board board;
    std::optional<std::pair<int,int>> selected; // currently selected square, if any
    std::vector<Move> selectedMoves;             // legal destinations for the selection

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window.close();

            if (event.type == sf::Event::MouseButtonPressed &&
                event.mouseButton.button == sf::Mouse::Left &&
                board.sideToMove == Color::WHITE) {

                int col = event.mouseButton.x / SQUARE;
                int row = BOARD_SIZE - 1 - (event.mouseButton.y / SQUARE);

                if (!selected) {
                    Piece p = board.at(row, col);
                    if (p.color == Color::WHITE) {
                        selected = {row, col};
                        selectedMoves.clear();
                        for (auto& m : MoveGen::legalMoves(board, Color::WHITE))
                            if (m.fromRow == row && m.fromCol == col) selectedMoves.push_back(m);
                    }
                } else {
                    bool moved = false;
                    for (auto& m : selectedMoves) {
                        if (m.toRow == row && m.toCol == col) {
                            board.makeMove(m);
                            moved = true;

                            // AI reply
                            Move aiMove;
                            if (AI::findBestMove(board, Color::BLACK, AI_DEPTH, aiMove))
                                board.makeMove(aiMove);
                            break;
                        }
                    }
                    selected.reset();
                    selectedMoves.clear();
                    (void)moved;
                }
            }
        }

        window.clear();

        // squares
        for (int r = 0; r < BOARD_SIZE; ++r) {
            for (int c = 0; c < BOARD_SIZE; ++c) {
                sf::RectangleShape sq(sf::Vector2f(SQUARE, SQUARE));
                sq.setPosition(c * SQUARE, screenRow(r) * SQUARE);
                bool isSelected = selected && selected->first == r && selected->second == c;
                sq.setFillColor(isSelected ? HILITE : (((r + c) % 2 == 0) ? DARK : LIGHT));
                window.draw(sq);
            }
        }

        // legal-move dots for the current selection
        for (auto& m : selectedMoves) {
            sf::CircleShape dot(10);
            dot.setFillColor(sf::Color(50, 50, 50, 160));
            dot.setPosition(m.toCol * SQUARE + SQUARE/2 - 10, screenRow(m.toRow) * SQUARE + SQUARE/2 - 10);
            window.draw(dot);
        }

        // pieces (drawn as a colored letter - swap for sprite textures for a polished look)
        for (int r = 0; r < BOARD_SIZE; ++r) {
            for (int c = 0; c < BOARD_SIZE; ++c) {
                Piece p = board.at(r, c);
                if (p.isEmpty()) continue;
                sf::Text text(std::string(1, pieceLetter(p.type)), font, 40);
                text.setFillColor(p.color == Color::WHITE ? sf::Color::White : sf::Color::Black);
                text.setOutlineColor(sf::Color(120,120,120));
                text.setOutlineThickness(1.f);
                text.setPosition(c * SQUARE + SQUARE/2 - 12, screenRow(r) * SQUARE + SQUARE/2 - 22);
                window.draw(text);
            }
        }

        window.display();
    }
    return 0;
}
