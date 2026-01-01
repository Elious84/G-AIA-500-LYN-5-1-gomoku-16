#include "../include/AI.hpp"
#include <iostream>

AI::AI(Board& board, int myPlayer)
    : board(board),
      myPlayer(myPlayer),
      opponentPlayer(myPlayer == Board::PLAYER1 ? Board::PLAYER2 : Board::PLAYER1),
      tss(board, myPlayer) {}

Move AI::getBestMove() {
    std::cerr << "DEBUG: Using Threat Space Search..." << std::endl;

    Move bestMove = tss.findBestMove();

    if (!bestMove.isValid()) {
        std::cerr << "ERROR: TSS returned invalid move, falling back to center" << std::endl;
        // Fallback: retourne le centre ou un coup proche
        auto moves = board.getRelevantMoves();
        if (!moves.empty()) {
            bestMove = moves[0];
        }
    }

    std::cerr << "DEBUG: TSS searched " << tss.getNodesSearched() << " nodes" << std::endl;

    return bestMove;
}
