#ifndef AI_HPP
#define AI_HPP

#include "Board.hpp"
#include "Move.hpp"
#include "Pattern.hpp"
#include <limits>
#include <chrono>
#include <unordered_map>
#include <vector>

// Structure pour la table de transposition
struct TTEntry {
    int depth;
    int score;
    int flag; // 0 = exact, 1 = alpha, 2 = beta
    Move bestMove;
};

class AI {
private:
    Board& board;
    int myPlayer;
    int opponentPlayer;

    // Gestion du temps
    std::chrono::time_point<std::chrono::high_resolution_clock> startTime;
    int maxTimeMs;
    long long nodesSearched;

    // Transposition table
    std::unordered_map<uint64_t, TTEntry> transpositionTable;

    // Killer moves (coups qui ont causé des coupures alpha-beta)
    Move killerMoves[100][2]; // [depth][slot]

    // History heuristic
    int history[Board::SIZE][Board::SIZE];

    // Vérifie si le temps est écoulé
    bool isTimeUp() const {
        auto now = std::chrono::high_resolution_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - startTime);
        return elapsed.count() >= maxTimeMs;
    }

    // Hash simple pour la transposition table
    uint64_t hashPosition();

    // Évaluation de position améliorée
    int evaluatePosition();

    // Minimax avec alpha-beta et optimisations
    int alphaBeta(int depth, int alpha, int beta, bool isMaximizing);

    // Génère et ordonne les coups candidats
    std::vector<Move> generateOrderedMoves(int depth);

    // Trouve un coup gagnant immédiat
    Move findWinningMove(int player);

    // Calcule un score pour ordonner les coups
    int scoreMoveForOrdering(const Move& move, int depth);

public:
    AI(Board& board, int myPlayer);
    Move getBestMove();

    // Configure le temps maximum
    void setMaxTime(int ms) { maxTimeMs = ms; }
};

#endif
