#ifndef PATTERN_HPP
#define PATTERN_HPP

#include "Board.hpp"
#include "Move.hpp"
#include <vector>

// Types de patterns dans Gomoku
enum PatternType {
    FIVE = 0,           // XXXXX - Victoire
    OPEN_FOUR,          // _XXXX_ - Menace de victoire (non bloquable)
    FOUR,               // XXXX_ ou _XXXX - Quatre alignés
    OPEN_THREE,         // _XXX_ - Trois ouverts
    BROKEN_THREE,       // XX_X ou X_XX - Trois cassés
    THREE,              // XXX_ ou _XXX - Trois
    OPEN_TWO,           // _XX_ - Deux ouverts
    TWO,                // XX_ ou _XX - Deux
    ONE,                // X - Un seul
    NONE                // Pas de pattern
};

// Représente un pattern détecté sur le plateau
struct Pattern {
    PatternType type;
    Move position;      // Position centrale du pattern
    int direction;      // Direction (0-3: horizontal, vertical, diag1, diag2)
    int player;         // Joueur qui possède ce pattern

    Pattern() : type(NONE), position(), direction(0), player(0) {}
    Pattern(PatternType t, Move pos, int dir, int p)
        : type(t), position(pos), direction(dir), player(p) {}

    // Score du pattern (plus c'est dangereux, plus le score est élevé)
    int getScore() const {
        switch(type) {
            case FIVE: return 100000000;
            case OPEN_FOUR: return 10000000;
            case FOUR: return 100000;
            case OPEN_THREE: return 10000;
            case BROKEN_THREE: return 1000;
            case THREE: return 100;
            case OPEN_TWO: return 10;
            case TWO: return 1;
            default: return 0;
        }
    }

    bool isThreat() const {
        return type >= OPEN_FOUR && type <= THREE;
    }
};

class PatternDetector {
private:
    const Board& board;

    // Directions: horizontal, vertical, diag1 (\), diag2 (/)
    static constexpr int dx[4] = {1, 0, 1, 1};
    static constexpr int dy[4] = {0, 1, 1, -1};

    // Analyse une ligne dans une direction
    PatternType analyzeLine(int x, int y, int dir, int player, int& length, int& openEnds) const;

    // Compte les pions consécutifs dans une direction
    int countConsecutive(int x, int y, int dirX, int dirY, int player) const;

    // Vérifie si une position est vide
    bool isEmpty(int x, int y) const;

    // Vérifie si une position est dans les limites
    bool inBounds(int x, int y) const;

public:
    PatternDetector(const Board& b) : board(b) {}

    // Détecte tous les patterns pour un joueur
    std::vector<Pattern> detectPatterns(int player) const;

    // Détecte les patterns autour d'une position spécifique
    std::vector<Pattern> detectPatternsAt(int x, int y, int player) const;

    // Trouve le meilleur pattern pour un joueur
    Pattern findBestPattern(int player) const;

    // Vérifie si un coup crée un pattern spécifique
    PatternType getPatternForMove(int x, int y, int dir, int player) const;

    // Détecte les double-threats (menaces multiples)
    bool hasDoubleThreat(int player) const;
};

#endif // PATTERN_HPP
