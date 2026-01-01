#include "../include/Threat.hpp"
#include <algorithm>
#include <set>

std::vector<Threat> ThreatGenerator::generateThreats(int player) {
    std::vector<Threat> threats;
    std::set<std::pair<int, int>> checkedMoves;

    // Parcourt toutes les cases vides proches des pions existants
    for (int y = 0; y < Board::SIZE; y++) {
        for (int x = 0; x < Board::SIZE; x++) {
            if (board.getCell(x, y) != Board::EMPTY) continue;

            // Évite de vérifier deux fois le même coup
            if (checkedMoves.count({x, y})) continue;
            checkedMoves.insert({x, y});

            // Vérifie si ce coup est proche d'un pion existant
            bool isRelevant = false;
            for (int dy = -2; dy <= 2 && !isRelevant; dy++) {
                for (int dx = -2; dx <= 2 && !isRelevant; dx++) {
                    int nx = x + dx;
                    int ny = y + dy;
                    if (nx >= 0 && nx < Board::SIZE && ny >= 0 && ny < Board::SIZE) {
                        if (board.getCell(nx, ny) != Board::EMPTY) {
                            isRelevant = true;
                        }
                    }
                }
            }

            if (!isRelevant && board.getMoveCount() > 0) continue;

            // Simule le coup et vérifie les patterns créés
            board.makeMove(x, y, player);

            // Vérifie toutes les directions
            PatternDetector tempDetector(board);
            auto patterns = tempDetector.detectPatternsAt(x, y, player);

            for (const auto& pattern : patterns) {
                if (pattern.isThreat() || pattern.type == FIVE) {
                    threats.push_back(Threat(Move(x, y), pattern.type, player));
                    break; // Un seul threat par coup (le meilleur)
                }
            }

            board.undoMove(x, y);
        }
    }

    // Trie par priorité décroissante
    std::sort(threats.begin(), threats.end());

    return threats;
}

std::vector<Threat> ThreatGenerator::generateWinningThreats(int player) {
    std::vector<Threat> threats;

    for (int y = 0; y < Board::SIZE; y++) {
        for (int x = 0; x < Board::SIZE; x++) {
            if (board.getCell(x, y) != Board::EMPTY) continue;

            board.makeMove(x, y, player);

            // Vérifie si ce coup gagne directement
            if (board.checkWin(x, y, player)) {
                threats.push_back(Threat(Move(x, y), FIVE, player));
                board.undoMove(x, y);
                return threats; // Un seul coup gagnant suffit
            }

            // Vérifie si ce coup crée un OPEN_FOUR (victoire au prochain tour)
            PatternDetector tempDetector(board);
            auto patterns = tempDetector.detectPatternsAt(x, y, player);

            for (const auto& pattern : patterns) {
                if (pattern.type == OPEN_FOUR) {
                    threats.push_back(Threat(Move(x, y), OPEN_FOUR, player));
                    break;
                }
            }

            board.undoMove(x, y);
        }
    }

    std::sort(threats.begin(), threats.end());
    return threats;
}

std::vector<Threat> ThreatGenerator::generateFourThreats(int player) {
    std::vector<Threat> threats;

    for (int y = 0; y < Board::SIZE; y++) {
        for (int x = 0; x < Board::SIZE; x++) {
            if (board.getCell(x, y) != Board::EMPTY) continue;

            board.makeMove(x, y, player);

            PatternDetector tempDetector(board);
            auto patterns = tempDetector.detectPatternsAt(x, y, player);

            for (const auto& pattern : patterns) {
                if (pattern.type == FOUR || pattern.type == OPEN_FOUR) {
                    threats.push_back(Threat(Move(x, y), pattern.type, player));
                    break;
                }
            }

            board.undoMove(x, y);
        }
    }

    std::sort(threats.begin(), threats.end());
    return threats;
}

std::vector<Move> ThreatGenerator::generateDefenses(const Threat& threat, int defender) {
    std::vector<Move> defenses;

    // Pour un FIVE (coup gagnant), la seule défense est de jouer CE coup
    if (threat.type == FIVE) {
        defenses.push_back(threat.move);
        return defenses;
    }

    // Pour un OPEN_FOUR ou FOUR, il faut bloquer directement
    if (threat.type == OPEN_FOUR || threat.type == FOUR) {
        // Simule le coup de menace pour voir où défendre
        board.makeMove(threat.move.x, threat.move.y, threat.player);

        // Cherche les positions qui bloquent
        for (int dir = 0; dir < 4; dir++) {
            int dx[] = {1, 0, 1, 1};
            int dy[] = {0, 1, 1, -1};

            // Vérifie dans les deux sens de chaque direction
            for (int mult = -4; mult <= 4; mult++) {
                if (mult == 0) continue;
                int x = threat.move.x + dx[dir] * mult;
                int y = threat.move.y + dy[dir] * mult;

                if (x >= 0 && x < Board::SIZE && y >= 0 && y < Board::SIZE) {
                    if (board.getCell(x, y) == Board::EMPTY) {
                        // Vérifie si ce coup bloque vraiment
                        board.undoMove(threat.move.x, threat.move.y);
                        board.makeMove(x, y, defender);

                        // Revérifie si la menace existe toujours
                        board.makeMove(threat.move.x, threat.move.y, threat.player);
                        PatternDetector tempDetector(board);
                        auto patterns = tempDetector.detectPatternsAt(threat.move.x, threat.move.y, threat.player);

                        bool blocked = true;
                        for (const auto& p : patterns) {
                            if (p.type == threat.type) {
                                blocked = false;
                                break;
                            }
                        }

                        if (blocked) {
                            defenses.push_back(Move(x, y));
                        }

                        board.undoMove(threat.move.x, threat.move.y);
                        board.undoMove(x, y);
                        board.makeMove(threat.move.x, threat.move.y, threat.player);
                    }
                }
            }
        }

        board.undoMove(threat.move.x, threat.move.y);
    }

    return defenses;
}

Move ThreatGenerator::findBestDefense(const Threat& threat, int defender) {
    auto defenses = generateDefenses(threat, defender);

    if (defenses.empty()) {
        return Move(); // Pas de défense possible
    }

    // Prend la première défense (on pourrait améliorer ça)
    return defenses[0];
}

std::vector<Move> ThreatGenerator::generateCounterThreats(const Threat& threat, int defender) {
    std::vector<Move> counterMoves;

    // D'abord, génère les défenses
    auto defenses = generateDefenses(threat, defender);

    // Ensuite, parmi les défenses, cherche celles qui créent aussi une menace
    for (const auto& defense : defenses) {
        board.makeMove(defense.x, defense.y, defender);

        PatternDetector tempDetector(board);
        auto patterns = tempDetector.detectPatternsAt(defense.x, defense.y, defender);

        // Si ce coup défensif crée aussi une menace, c'est un contre-threat
        for (const auto& pattern : patterns) {
            if (pattern.isThreat()) {
                counterMoves.push_back(defense);
                break;
            }
        }

        board.undoMove(defense.x, defense.y);
    }

    return counterMoves;
}

bool ThreatGenerator::hasWinningThreat(int player) {
    auto threats = generateWinningThreats(player);
    return !threats.empty();
}

std::vector<Move> ThreatGenerator::generateCandidateMoves(int player, int opponent) {
    std::vector<Move> candidates;
    std::set<std::pair<int, int>> uniqueMoves;

    // 1. Coups gagnants
    auto winThreats = generateWinningThreats(player);
    for (const auto& threat : winThreats) {
        if (!uniqueMoves.count({threat.move.x, threat.move.y})) {
            candidates.push_back(threat.move);
            uniqueMoves.insert({threat.move.x, threat.move.y});
        }
    }

    // 2. Défenses contre les menaces adverses
    auto opponentThreats = generateWinningThreats(opponent);
    for (const auto& threat : opponentThreats) {
        auto defenses = generateDefenses(threat, player);
        for (const auto& defense : defenses) {
            if (!uniqueMoves.count({defense.x, defense.y})) {
                candidates.push_back(defense);
                uniqueMoves.insert({defense.x, defense.y});
            }
        }
    }

    // 3. Nos menaces
    auto myThreats = generateThreats(player);
    for (const auto& threat : myThreats) {
        if (candidates.size() >= 20) break; // Limite le nombre de candidats
        if (!uniqueMoves.count({threat.move.x, threat.move.y})) {
            candidates.push_back(threat.move);
            uniqueMoves.insert({threat.move.x, threat.move.y});
        }
    }

    return candidates;
}
