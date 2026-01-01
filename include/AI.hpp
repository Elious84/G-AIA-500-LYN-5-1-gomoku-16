#ifndef AI_HPP
#define AI_HPP

#include "Board.hpp"
#include "Move.hpp"
#include "ThreatSpaceSearch.hpp"
#include <limits>
#include <chrono>

class AI {
private:
    Board& board;
    int myPlayer;
    int opponentPlayer;
    ThreatSpaceSearch tss;

public:
    AI(Board& board, int myPlayer);
    Move getBestMove();
};

#endif
