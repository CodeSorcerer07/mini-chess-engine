CXX = g++
CXXFLAGS = -std=c++17 -O2 -Iinclude
CORE_SRC = src/Board.cpp src/MoveGen.cpp src/AI.cpp

.PHONY: all console gui clean

all: console

# Console version - no external dependencies, builds anywhere with g++
console:
	$(CXX) $(CXXFLAGS) $(CORE_SRC) src/main_console.cpp -o mini_chess_console

# Graphical version - requires SFML (see README.md for install instructions)
gui:
	$(CXX) $(CXXFLAGS) $(CORE_SRC) gui/main_sfml.cpp -o mini_chess_gui \
		-lsfml-graphics -lsfml-window -lsfml-system

clean:
	rm -f mini_chess_console mini_chess_gui
