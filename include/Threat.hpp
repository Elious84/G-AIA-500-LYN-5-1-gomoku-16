#ifndef THREAT_HPP
#define THREAT_HPP

#include "Board.hpp"
#include "Move.hpp"
#include "Pattern.hpp"
#include <vector>
#include <set>

// Représente une menace (un coup qui crée un pattern dangereux)
struct Threat {
    Move move;              // Le coup à jouer
    PatternType type;       // Type de pattern créé
    int player;             // Joueur qui crée la menace
    int priority;           // Priorité de la menace (plus élevé = plus urgent)

    Threat() : move(), type(NONE), player(0), priority(0) {}
    Threat(Move m, PatternType t, int p)
        : move(m), type(t), player(p), priority(calculatePriority(t)) {}

    static int calculatePriority(PatternType type) {
        switch(type) {
            case FIVE: return 1000000;
            case OPEN_FOUR: return 100000;
            case FOUR: return 10000;
            case OPEN_THREE: return 1000;
            case BROKEN_THREE: return 500;
            case THREE: return 100;
            default: return 0;
        }
    }

    bool operator<(const Threat& other) const {
        return priority > other.priority;  // Ordre décroissant de priorité
    }

    bool isForcingThreat() const {
        // Une menace forçante nécessite une réponse immédiate
        return type == OPEN_FOUR || type == FOUR || type == FIVE;
    }
};

class ThreatGenerator {
private:
    Board& board;
    const PatternDetector& detector;

    // Vérifie si un coup est une défense valide
    bool isValidDefense(const Move& move, const Threat& threat, int defender);

public:
    ThreatGenerator(Board& b, const PatternDetector& d)
        : board(b), detector(d) {}

    // Génère toutes les menaces pour un joueur
    std::vector<Threat> generateThreats(int player);

    // Génère les menaces de victoire forcée (FIVE, OPEN_FOUR)
    std::vector<Threat> generateWinningThreats(int player);

    // Génère les menaces de FOUR (besoin de défense)
    std::vector<Threat> generateFourThreats(int player);

    // Génère les défenses possibles contre une menace
    std::vector<Move> generateDefenses(const Threat& threat, int defender);

    // Génère les contre-menaces (défenses + contre-attaque)
    std::vector<Move> generateCounterThreats(const Threat& threat, int defender);

    // Trouve le meilleur coup défensif contre une menace
    Move findBestDefense(const Threat& threat, int defender);

    // Vérifie si un joueur a une menace gagnante
    bool hasWinningThreat(int player);

    // Génère les coups candidats (menaces + défenses)
    std::vector<Move> generateCandidateMoves(int player, int opponent);
};

// Séquence de menaces (pour VCF - Victory by Continuous Fours)
struct ThreatSequence {
    std::vector<Threat> threats;
    bool isWinning;

    ThreatSequence() : isWinning(false) {}

    void addThreat(const Threat& threat) {
        threats.push_back(threat);
    }

    int length() const {
        return threats.size();
    }

    bool isEmpty() const {
        return threats.empty();
    }
};

#endif // THREAT_HPP
