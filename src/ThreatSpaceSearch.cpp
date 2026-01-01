#include "../include/ThreatSpaceSearch.hpp"
#include <algorithm>
#include <iostream>

Move ThreatSpaceSearch::findBestMove() {
    startTime = std::chrono::high_resolution_clock::now();
    nodesSearched = 0;

    std::cerr << "DEBUG TSS: Starting search..." << std::endl;

    // 1. Vérifie si on peut gagner immédiatement
    Move winMove = findWinningMove();
    if (winMove.isValid()) {
        std::cerr << "DEBUG TSS: Found winning move at " << winMove.x << "," << winMove.y << std::endl;
        return winMove;
    }

    // 2. Vérifie si on doit bloquer une menace adverse
    Move blockMove = findBlockingMove();
    if (blockMove.isValid()) {
        std::cerr << "DEBUG TSS: Found blocking move at " << blockMove.x << "," << blockMove.y << std::endl;
        return blockMove;
    }

    // 3. VCF désactivé temporairement pour performance
    // Move vcfMove = findVCFMove();
    // if (vcfMove.isValid()) {
    //     std::cerr << "DEBUG TSS: Found VCF move at " << vcfMove.x << "," << vcfMove.y << std::endl;
    //     return vcfMove;
    // }

    // 4. Sinon, utilise la génération de menaces et évaluation
    PatternDetector detector(board);
    ThreatGenerator generator(board, detector);

    auto candidates = generator.generateCandidateMoves(myPlayer, opponentPlayer);

    // Si pas de candidats, prend les coups pertinents du board
    if (candidates.empty()) {
        candidates = board.getRelevantMoves();
    }

    if (candidates.empty()) {
        candidates = board.getAvailableMoves();
    }

    if (candidates.empty()) {
        return Move();
    }

    // LIMITE les candidats pour performance (MAX 10)
    if (candidates.size() > 10) {
        candidates.resize(10);
    }

    // Évalue chaque candidat
    Move bestMove;
    int bestScore = std::numeric_limits<int>::min();

    std::cerr << "DEBUG TSS: Evaluating " << candidates.size() << " candidates..." << std::endl;

    // Profondeur réduite à 3 pour performance
    int searchDepth = 3;
    if (board.getMoveCount() > 10) {
        searchDepth = 4; // Plus profond en milieu de partie
    }

    for (const auto& move : candidates) {
        if (isTimeUp()) break;

        board.makeMove(move.x, move.y, myPlayer);
        // Après notre coup, c'est au tour de l'adversaire de maximiser SON score
        // On inverse donc le résultat
        int score = -alphaBeta(searchDepth, std::numeric_limits<int>::min(), std::numeric_limits<int>::max(), true);
        board.undoMove(move.x, move.y);

        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }
    }

    std::cerr << "DEBUG TSS: Best move " << bestMove.x << "," << bestMove.y
              << " (score: " << bestScore << ", nodes: " << nodesSearched << ")" << std::endl;

    return bestMove;
}

Move ThreatSpaceSearch::findWinningMove() {
    PatternDetector detector(board);
    ThreatGenerator generator(board, detector);

    auto threats = generator.generateWinningThreats(myPlayer);
    if (!threats.empty()) {
        return threats[0].move;
    }

    return Move();
}

Move ThreatSpaceSearch::findBlockingMove() {
    PatternDetector detector(board);
    ThreatGenerator generator(board, detector);

    auto opponentThreats = generator.generateWinningThreats(opponentPlayer);

    if (!opponentThreats.empty()) {
        // Bloque la menace la plus dangereuse
        Move defense = generator.findBestDefense(opponentThreats[0], myPlayer);
        if (defense.isValid()) {
            return defense;
        }

        // Si pas de défense possible, essaie de contre-attaquer
        auto myThreats = generator.generateWinningThreats(myPlayer);
        if (!myThreats.empty()) {
            return myThreats[0].move;
        }
    }

    return Move();
}

Move ThreatSpaceSearch::findVCFMove() {
    // Cherche une victoire par fours continus
    PatternDetector detector(board);
    ThreatGenerator generator(board, detector);

    auto fourThreats = generator.generateFourThreats(myPlayer);

    for (const auto& threat : fourThreats) {
        if (isTimeUp()) break;

        board.makeMove(threat.move.x, threat.move.y, myPlayer);

        // Vérifie si après ce coup, on peut forcer la victoire
        if (vcfSearch(myPlayer, 0, 20)) {
            board.undoMove(threat.move.x, threat.move.y);
            return threat.move;
        }

        board.undoMove(threat.move.x, threat.move.y);
    }

    return Move();
}

bool ThreatSpaceSearch::vcfSearch(int attacker, int depth, int maxDepth) {
    nodesSearched++;

    if (depth >= maxDepth || isTimeUp()) {
        return false;
    }

    int defender = (attacker == myPlayer) ? opponentPlayer : myPlayer;

    PatternDetector detector(board);
    ThreatGenerator generator(board, detector);

    // Génère les menaces de FOUR de l'attaquant
    auto threats = generator.generateFourThreats(attacker);

    for (const auto& threat : threats) {
        board.makeMove(threat.move.x, threat.move.y, attacker);

        // Si ce coup gagne, c'est bon
        if (board.checkWin(threat.move.x, threat.move.y, attacker)) {
            board.undoMove(threat.move.x, threat.move.y);
            return true;
        }

        // Génère toutes les défenses possibles
        auto defenses = generator.generateDefenses(threat, defender);

        // Si pas de défense, on a gagné
        if (defenses.empty()) {
            board.undoMove(threat.move.x, threat.move.y);
            return true;
        }

        // Vérifie si toutes les défenses mènent à une victoire
        bool allDefensesLose = true;
        for (const auto& defense : defenses) {
            board.makeMove(defense.x, defense.y, defender);

            // Continue la recherche VCF
            if (!vcfSearch(attacker, depth + 1, maxDepth)) {
                allDefensesLose = false;
            }

            board.undoMove(defense.x, defense.y);

            if (!allDefensesLose) break;
        }

        board.undoMove(threat.move.x, threat.move.y);

        if (allDefensesLose) {
            return true;
        }
    }

    return false;
}

bool ThreatSpaceSearch::vctSearch(int attacker, int depth, int maxDepth) {
    // VCT est similaire à VCF mais considère toutes les menaces, pas seulement les FOUR
    nodesSearched++;

    if (depth >= maxDepth || isTimeUp()) {
        return false;
    }

    int defender = (attacker == myPlayer) ? opponentPlayer : myPlayer;

    PatternDetector detector(board);
    ThreatGenerator generator(board, detector);

    auto threats = generator.generateThreats(attacker);

    for (const auto& threat : threats) {
        if (!threat.isForcingThreat()) continue;

        board.makeMove(threat.move.x, threat.move.y, attacker);

        if (board.checkWin(threat.move.x, threat.move.y, attacker)) {
            board.undoMove(threat.move.x, threat.move.y);
            return true;
        }

        auto defenses = generator.generateDefenses(threat, defender);

        if (defenses.empty()) {
            board.undoMove(threat.move.x, threat.move.y);
            return true;
        }

        bool allDefensesLose = true;
        for (const auto& defense : defenses) {
            board.makeMove(defense.x, defense.y, defender);

            if (!vctSearch(attacker, depth + 1, maxDepth)) {
                allDefensesLose = false;
            }

            board.undoMove(defense.x, defense.y);

            if (!allDefensesLose) break;
        }

        board.undoMove(threat.move.x, threat.move.y);

        if (allDefensesLose) {
            return true;
        }
    }

    return false;
}

int ThreatSpaceSearch::evaluatePosition() {
    PatternDetector detector(board);

    int score = 0;

    // Évalue les patterns de chaque joueur
    auto myPatterns = detector.detectPatterns(myPlayer);
    auto opponentPatterns = detector.detectPatterns(opponentPlayer);

    for (const auto& pattern : myPatterns) {
        score += pattern.getScore();
    }

    for (const auto& pattern : opponentPatterns) {
        score -= pattern.getScore();
    }

    return score;
}

int ThreatSpaceSearch::alphaBeta(int depth, int alpha, int beta, bool isMaximizing) {
    nodesSearched++;

    if (depth == 0 || isTimeUp()) {
        return evaluatePosition();
    }

    PatternDetector detector(board);
    ThreatGenerator generator(board, detector);

    int currentPlayer = isMaximizing ? myPlayer : opponentPlayer;
    int opponent = isMaximizing ? opponentPlayer : myPlayer;

    // Utilise les coups candidats du TSS
    auto moves = generator.generateCandidateMoves(currentPlayer, opponent);

    if (moves.empty()) {
        moves = board.getRelevantMoves();
    }

    if (moves.empty()) {
        return evaluatePosition();
    }

    // Limite le nombre de coups pour rester rapide (réduit à 8)
    if (moves.size() > 8) {
        moves.resize(8);
    }

    if (isMaximizing) {
        int maxScore = std::numeric_limits<int>::min();
        for (const auto& move : moves) {
            board.makeMove(move.x, move.y, currentPlayer);

            if (board.checkWin(move.x, move.y, currentPlayer)) {
                board.undoMove(move.x, move.y);
                return 10000000 + depth;
            }

            // Après le coup du maximizer, c'est au tour du minimizer
            int score = alphaBeta(depth - 1, alpha, beta, false);
            board.undoMove(move.x, move.y);

            maxScore = std::max(maxScore, score);
            alpha = std::max(alpha, score);

            if (beta <= alpha) {
                break;
            }
        }
        return maxScore;
    } else {
        int minScore = std::numeric_limits<int>::max();
        for (const auto& move : moves) {
            board.makeMove(move.x, move.y, currentPlayer);

            if (board.checkWin(move.x, move.y, currentPlayer)) {
                board.undoMove(move.x, move.y);
                return -10000000 - depth;
            }

            // Après le coup du minimizer, c'est au tour du maximizer
            int score = alphaBeta(depth - 1, alpha, beta, true);
            board.undoMove(move.x, move.y);

            minScore = std::min(minScore, score);
            beta = std::min(beta, score);

            if (beta <= alpha) {
                break;
            }
        }
        return minScore;
    }
}
