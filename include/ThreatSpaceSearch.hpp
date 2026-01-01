#ifndef THREAT_SPACE_SEARCH_HPP
#define THREAT_SPACE_SEARCH_HPP

#include "Board.hpp"
#include "Move.hpp"
#include "Pattern.hpp"
#include "Threat.hpp"
#include <chrono>
#include <limits>

class ThreatSpaceSearch {
private:
    Board& board;
    int myPlayer;
    int opponentPlayer;

    // Compteurs de statistiques
    long long nodesSearched;
    std::chrono::time_point<std::chrono::high_resolution_clock> startTime;
    int maxTimeMs;

    // Vérifie si le temps est écoulé
    bool isTimeUp() const {
        auto now = std::chrono::high_resolution_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - startTime);
        return elapsed.count() >= maxTimeMs;
    }

    // VCF (Victory by Continuous Fours) search
    bool vcfSearch(int attacker, int depth, int maxDepth);

    // VCT (Victory by Continuous Threats) search
    bool vctSearch(int attacker, int depth, int maxDepth);

    // Recherche défensive (trouve si le défenseur peut arrêter l'attaque)
    bool defensiveSearch(int defender, const Threat& threat, int depth, int maxDepth);

    // Évalue une position
    int evaluatePosition();

    // Recherche alpha-beta classique (fallback)
    int alphaBeta(int depth, int alpha, int beta, bool isMaximizing);

public:
    ThreatSpaceSearch(Board& b, int player)
        : board(b),
          myPlayer(player),
          opponentPlayer(player == Board::PLAYER1 ? Board::PLAYER2 : Board::PLAYER1),
          nodesSearched(0),
          maxTimeMs(4500) {} // 4.5 secondes max (on garde 0.5s de marge)

    // Trouve le meilleur coup avec TSS
    Move findBestMove();

    // Recherche de victoire forcée
    Move findWinningMove();

    // Recherche de blocage obligatoire
    Move findBlockingMove();

    // Recherche VCF
    Move findVCFMove();

    // Obtient les statistiques de recherche
    long long getNodesSearched() const { return nodesSearched; }

    // Configure le temps maximum
    void setMaxTime(int ms) { maxTimeMs = ms; }
};

#endif // THREAT_SPACE_SEARCH_HPP
