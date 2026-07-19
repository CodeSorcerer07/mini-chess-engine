# MiniChess Engine & AI

A from-scratch C++ chess engine for a reduced piece set — **1 King, 1 Rook,
1 Knight, and 2 Pawns per side** on a standard 8x8 board — with a Minimax +
Alpha-Beta AI opponent. Game logic is fully decoupled from rendering: the
same `Board` / `MoveGen` / `AI` core powers both a dependency-free console
UI and an optional SFML graphical UI.

```
mini-chess-engine/
├── include/          # headers: Types, Board, MoveGen, AI
├── src/               # core engine + console UI (main_console.cpp)
├── gui/               # SFML graphical UI (main_sfml.cpp)
├── Makefile
└── README.md
```

## Starting position

```
8 r n . . k . . .      Black: Rook a8, Knight b8, King e8, Pawns d7 & f7
7 . . . p . p . .
6 . . . . . . . .
5 . . . . . . . .
4 . . . . . . . .
3 . . . . . . . .
2 . . . P . P . .
1 r n . . k . . .      White: Rook a1, Knight b1, King e1, Pawns d2 & f2
  a b c d e f g h
```

Note the rooks face each other on the open a-file from move one — it makes
for a sharp, tactical opening rather than the slow build-up of full chess.

## Build — console version (no dependencies)

Works with just g++/clang, no libraries to install:

```bash
make console
./mini_chess_console          # AI search depth defaults to 4
./mini_chess_console 6        # or pass a custom depth
```

Enter moves in `<from><to>` algebraic notation, e.g. `d2d4`, `b1c3`.

## Build — graphical version (SFML)

Install SFML first:

```bash
# Debian/Ubuntu
sudo apt-get install libsfml-dev

# macOS (Homebrew)
brew install sfml

# Windows
# Download SFML from https://www.sfml-dev.org/download.php and follow the
# platform setup guide for your compiler (MinGW / MSVC / CLion).
```

Then:

```bash
make gui
./mini_chess_gui
```

Click a White piece to see its legal moves highlighted, click a destination
to play it — the AI replies automatically.

## Algorithms used

See `MiniChess_Algorithms_and_Design.pdf` for the full write-up. In short:

- **Board representation**: 8x8 array of `Piece{type, color}`.
- **Move generation**: per-piece rules for King (1-step), Rook (sliding),
  Knight (L-jumps), Pawn (forward/2-step/diagonal capture/promotion).
- **Legality filtering**: a pseudo-legal move is only legal if making it does
  not leave the mover's own king in check (checked via `isSquareAttacked`).
- **Search**: Minimax with Alpha-Beta pruning, fixed-depth (default 4 ply).
- **Evaluation**: material balance + centre-control bonus + mobility
  (legal-move count) + a check penalty/bonus.

## Deploying this project to Git / GitHub

1. **Initialize the repository** (run inside `mini-chess-engine/`):
   ```bash
   git init
   git add .
   git commit -m "Initial commit: MiniChess engine with Minimax + Alpha-Beta AI"
   ```

2. **Create an empty repository on GitHub**
   Go to https://github.com/new, name it e.g. `mini-chess-engine`, do **not**
   initialize it with a README/license (you already have one locally), then
   create it.

3. **Link your local repo to GitHub and push:**
   ```bash
   git branch -M main
   git remote add origin https://github.com/<your-username>/mini-chess-engine.git
   git push -u origin main
   ```
   (First time pushing from this machine? GitHub will prompt for
   authentication — use a Personal Access Token as the password, or set up
   SSH keys via `ssh-keygen` and use the `git@github.com:...` remote URL
   instead of the `https://` one.)

4. **Every future change:**
   ```bash
   git add .
   git commit -m "Describe what changed"
   git push
   ```

5. **Optional polish for your resume/portfolio:**
   - Add build status via GitHub Actions (compile `mini_chess_console` on
     every push) so the repo shows a green "CI passing" badge.
   - Add a short GIF/screenshot of the SFML GUI to the top of the README —
     recruiters skim READMEs, not code.
   - Tag a release (`git tag v1.0 && git push --tags`) once it's stable.

## Known limitations (by design, given the reduced piece set)

- No draw-by-repetition or 50-move-rule detection.
- Pawn promotion always produces a Rook (no Queen exists in this piece set).
- No castling or en passant (not meaningful with only 1 rook / no queen).
