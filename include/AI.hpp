#ifndef AI_HPP
#define AI_HPP

#include "Board.hpp"
#include "Move.hpp"
#include <limits>
#include <chrono>

class AI {
private:
    Board& board;
    int myPlayer;
    int opponentPlayer;

    static const int WIN_SCORE = 1000000;
    static const int MAX_DEPTH = 4;

    int minimax(int depth, int alpha, int beta, bool isMaximizing);
    int evaluateBoard();
    int evaluateLine(int count, int openEnds);
    int evaluatePosition(int x, int y, int player);
    int countPattern(int x, int y, int dx, int dy, int player, int& openEnds);

    Move findWinningMove();
    Move findBlockingMove();
    Move findThreatMove();

public:
    AI(Board& board, int myPlayer);
    Move getBestMove();
};

#endif
