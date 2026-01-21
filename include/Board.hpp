#ifndef BOARD_HPP
#define BOARD_HPP

#include <vector>
#include <string>
#include "Move.hpp"

class Board {
public:
    static const int SIZE = 20;
    static const int EMPTY = 0;
    static const int PLAYER1 = 1;
    static const int PLAYER2 = 2;

private:
    std::vector<std::vector<int>> grid;
    int moveCount;

public:
    Board();
    void reset();
    bool isValidMove(int x, int y) const;
    void makeMove(int x, int y, int player);
    void setCell(int x, int y, int player);  // Force placement (for BOARD command)
    void undoMove(int x, int y);
    int getCell(int x, int y) const;

    bool checkWin(int x, int y, int player) const;
    bool isFull() const;
    int getMoveCount() const { return moveCount; }

    std::vector<Move> getAvailableMoves() const;
    std::vector<Move> getRelevantMoves() const;
    void display() const;

private:
    int countDirection(int x, int y, int dx, int dy, int player) const;
};

#endif
