#include "../include/Pattern.hpp"
#include <algorithm>

bool PatternDetector::inBounds(int x, int y) const {
    return x >= 0 && x < Board::SIZE && y >= 0 && y < Board::SIZE;
}

bool PatternDetector::isEmpty(int x, int y) const {
    return inBounds(x, y) && board.getCell(x, y) == Board::EMPTY;
}

int PatternDetector::countConsecutive(int x, int y, int dirX, int dirY, int player) const {
    int count = 0;
    int nx = x;
    int ny = y;

    while (inBounds(nx, ny) && board.getCell(nx, ny) == player) {
        count++;
        nx += dirX;
        ny += dirY;
    }

    return count;
}

PatternType PatternDetector::analyzeLine(int x, int y, int dir, int player, int& length, int& openEnds) const {
    int dirX = dx[dir];
    int dirY = dy[dir];

    // Compte dans les deux directions
    int countPos = countConsecutive(x + dirX, y + dirY, dirX, dirY, player);
    int countNeg = countConsecutive(x - dirX, y - dirY, -dirX, -dirY, player);

    length = 1 + countPos + countNeg;  // +1 pour la position actuelle
    openEnds = 0;

    // Vérifie les extrémités ouvertes
    int endPosX = x + dirX * (countPos + 1);
    int endPosY = y + dirY * (countPos + 1);
    int endNegX = x - dirX * (countNeg + 1);
    int endNegY = y - dirY * (countNeg + 1);

    if (isEmpty(endPosX, endPosY)) openEnds++;
    if (isEmpty(endNegX, endNegY)) openEnds++;

    // Détection FIVE
    if (length >= 5) {
        return FIVE;
    }

    // Détection FOUR
    if (length == 4) {
        if (openEnds == 2) return OPEN_FOUR;
        if (openEnds == 1) return FOUR;
    }

    // Détection THREE
    if (length == 3) {
        if (openEnds == 2) return OPEN_THREE;
        if (openEnds == 1) return THREE;

        // Vérifie broken three (XX_X ou X_XX)
        // Regarde si on peut faire 4 avec un espace
        for (int i = -3; i <= 3; i++) {
            if (i == 0) continue;
            int checkX = x + dirX * i;
            int checkY = y + dirY * i;
            if (isEmpty(checkX, checkY)) {
                // Simule le placement
                // Compte dans la direction positive depuis la position vide
                int checkPos = countConsecutive(checkX + dirX, checkY + dirY, dirX, dirY, player);
                int checkNeg = countConsecutive(checkX - dirX, checkY - dirY, -dirX, -dirY, player);
                int potentialLength = 1 + checkPos + checkNeg;

                if (potentialLength == 4) {
                    return BROKEN_THREE;
                }
            }
        }
    }

    // Détection TWO
    if (length == 2) {
        if (openEnds == 2) return OPEN_TWO;
        if (openEnds == 1) return TWO;
    }

    if (length == 1) return ONE;

    return NONE;
}

std::vector<Pattern> PatternDetector::detectPatternsAt(int x, int y, int player) const {
    std::vector<Pattern> patterns;

    // Ne détecte que si la case appartient au joueur
    if (board.getCell(x, y) != player) {
        return patterns;
    }

    // Vérifie dans les 4 directions
    for (int dir = 0; dir < 4; dir++) {
        int length = 0;
        int openEnds = 0;
        PatternType type = analyzeLine(x, y, dir, player, length, openEnds);

        if (type != NONE && type != ONE) {
            patterns.push_back(Pattern(type, Move(x, y), dir, player));
        }
    }

    return patterns;
}

std::vector<Pattern> PatternDetector::detectPatterns(int player) const {
    std::vector<Pattern> patterns;

    for (int y = 0; y < Board::SIZE; y++) {
        for (int x = 0; x < Board::SIZE; x++) {
            if (board.getCell(x, y) == player) {
                auto localPatterns = detectPatternsAt(x, y, player);
                patterns.insert(patterns.end(), localPatterns.begin(), localPatterns.end());
            }
        }
    }

    return patterns;
}

Pattern PatternDetector::findBestPattern(int player) const {
    auto patterns = detectPatterns(player);

    if (patterns.empty()) {
        return Pattern();
    }

    // Trouve le pattern avec le score le plus élevé
    return *std::max_element(patterns.begin(), patterns.end(),
        [](const Pattern& a, const Pattern& b) {
            return a.getScore() < b.getScore();
        });
}

PatternType PatternDetector::getPatternForMove(int x, int y, int dir, int player) const {
    if (!isEmpty(x, y)) {
        return NONE;
    }

    int length = 0;
    int openEnds = 0;
    return analyzeLine(x, y, dir, player, length, openEnds);
}

bool PatternDetector::hasDoubleThreat(int player) const {
    auto patterns = detectPatterns(player);

    int threatCount = 0;
    for (const auto& pattern : patterns) {
        if (pattern.type == OPEN_THREE || pattern.type == OPEN_FOUR || pattern.type == FOUR) {
            threatCount++;
            if (threatCount >= 2) {
                return true;
            }
        }
    }

    return false;
}
