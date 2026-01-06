#include "../include/AI.hpp"
#include <iostream>
#include <algorithm>
#include <cstring>

AI::AI(Board& board, int myPlayer)
    : board(board),
      myPlayer(myPlayer),
      opponentPlayer(myPlayer == Board::PLAYER1 ? Board::PLAYER2 : Board::PLAYER1),
      maxTimeMs(4500),
      nodesSearched(0) {

    // Initialise les killer moves et history
    std::memset(killerMoves, 0, sizeof(killerMoves));
    std::memset(history, 0, sizeof(history));
}

Move AI::getBestMove() {
    startTime = std::chrono::high_resolution_clock::now();
    nodesSearched = 0;
    transpositionTable.clear();

    std::cerr << "DEBUG AI: Starting search..." << std::endl;

    // 1. Vérifie si on peut gagner immédiatement
    Move winMove = findWinningMove(myPlayer);
    if (winMove.isValid()) {
        std::cerr << "DEBUG AI: Found immediate win at " << winMove.x << "," << winMove.y << std::endl;
        return winMove;
    }

    // 2. Vérifie si on doit bloquer une victoire adverse
    Move blockMove = findWinningMove(opponentPlayer);
    if (blockMove.isValid()) {
        std::cerr << "DEBUG AI: Blocking opponent win at " << blockMove.x << "," << blockMove.y << std::endl;
        return blockMove;
    }

    // 3. Iterative Deepening: commence à profondeur 1 et augmente progressivement
    Move bestMove;
    int bestScore = std::numeric_limits<int>::min();

    for (int depth = 1; depth <= 11; depth++) {
        if (isTimeUp()) break;

        int score = alphaBeta(depth, std::numeric_limits<int>::min(),
                             std::numeric_limits<int>::max(), true);

        // Récupère le meilleur coup de la TT
        uint64_t hash = hashPosition();
        if (transpositionTable.count(hash)) {
            Move move = transpositionTable[hash].bestMove;
            if (move.isValid()) {
                bestMove = move;
                bestScore = score;
                std::cerr << "DEBUG AI: Depth " << depth << " complete, score: " << score
                          << ", move: " << move.x << "," << move.y
                          << ", nodes: " << nodesSearched << std::endl;
            }
        }

        // Si on trouve un coup gagnant certain, pas besoin d'aller plus profond
        if (score > 9000000) {
            std::cerr << "DEBUG AI: Found winning sequence!" << std::endl;
            break;
        }
    }

    if (!bestMove.isValid()) {
        std::cerr << "WARNING: No move from search, using fallback" << std::endl;
        auto moves = board.getRelevantMoves();
        if (!moves.empty()) {
            bestMove = moves[0];
        } else {
            bestMove = Move(Board::SIZE / 2, Board::SIZE / 2);
        }
    }

    std::cerr << "DEBUG AI: Final move " << bestMove.x << "," << bestMove.y
              << " (score: " << bestScore << ", nodes: " << nodesSearched << ")" << std::endl;

    return bestMove;
}

Move AI::findWinningMove(int player) {
    for (int y = 0; y < Board::SIZE; y++) {
        for (int x = 0; x < Board::SIZE; x++) {
            if (board.getCell(x, y) == Board::EMPTY) {
                board.makeMove(x, y, player);
                bool wins = board.checkWin(x, y, player);
                board.undoMove(x, y);

                if (wins) {
                    return Move(x, y);
                }
            }
        }
    }
    return Move();
}

uint64_t AI::hashPosition() {
    // Hash simple basé sur les positions des pions
    uint64_t hash = 0;
    for (int y = 0; y < Board::SIZE; y++) {
        for (int x = 0; x < Board::SIZE; x++) {
            int cell = board.getCell(x, y);
            if (cell != Board::EMPTY) {
                hash ^= ((uint64_t)cell << (x * Board::SIZE + y));
            }
        }
    }
    return hash;
}

int AI::evaluatePosition() {
    PatternDetector detector(board);

    int score = 0;

    // Évalue les patterns de chaque joueur
    auto myPatterns = detector.detectPatterns(myPlayer);
    auto opponentPatterns = detector.detectPatterns(opponentPlayer);

    // Pondère les patterns
    for (const auto& pattern : myPatterns) {
        int patternScore = pattern.getScore();
        // Multiplie les scores importants pour mieux les détecter
        if (pattern.type == OPEN_FOUR) patternScore *= 2;
        if (pattern.type == OPEN_THREE) patternScore *= 1.5;
        score += patternScore;
    }

    for (const auto& pattern : opponentPatterns) {
        int patternScore = pattern.getScore();
        // Défendre est légèrement plus important qu'attaquer
        if (pattern.type == OPEN_FOUR) patternScore *= 2.2;
        if (pattern.type == OPEN_THREE) patternScore *= 1.6;
        score -= patternScore;
    }

    // Bonus pour le contrôle du centre
    int centerBonus = 0;
    int center = Board::SIZE / 2;
    for (int dy = -2; dy <= 2; dy++) {
        for (int dx = -2; dx <= 2; dx++) {
            int x = center + dx;
            int y = center + dy;
            if (x >= 0 && x < Board::SIZE && y >= 0 && y < Board::SIZE) {
                if (board.getCell(x, y) == myPlayer) {
                    centerBonus += (3 - std::abs(dx)) + (3 - std::abs(dy));
                }
            }
        }
    }
    score += centerBonus;

    return score;
}

int AI::scoreMoveForOrdering(const Move& move, int depth) {
    int score = 0;

    // 1. Killer moves en premier
    for (int i = 0; i < 2; i++) {
        if (killerMoves[depth][i].x == move.x && killerMoves[depth][i].y == move.y) {
            score += 10000;
            break;
        }
    }

    // 2. History heuristic
    score += history[move.x][move.y];

    // 3. Proximité du centre
    int center = Board::SIZE / 2;
    int distFromCenter = std::abs(move.x - center) + std::abs(move.y - center);
    score += (20 - distFromCenter) * 10;

    // 4. Proximité des autres pions (clustering)
    int neighbors = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) continue;
            int nx = move.x + dx;
            int ny = move.y + dy;
            if (nx >= 0 && nx < Board::SIZE && ny >= 0 && ny < Board::SIZE) {
                if (board.getCell(nx, ny) != Board::EMPTY) {
                    neighbors++;
                }
            }
        }
    }
    score += neighbors * 50;

    return score;
}

std::vector<Move> AI::generateOrderedMoves(int depth) {
    auto moves = board.getRelevantMoves();

    if (moves.empty()) {
        // Si pas de coups pertinents, prend le centre
        if (board.getMoveCount() == 0) {
            moves.push_back(Move(Board::SIZE / 2, Board::SIZE / 2));
        } else {
            moves = board.getAvailableMoves();
        }
    }

    // Limite le nombre de coups pour rester rapide
    const size_t MAX_MOVES = (depth <= 2) ? 15 : 10;

    if (moves.size() > MAX_MOVES) {
        // Ordonne par score
        std::sort(moves.begin(), moves.end(), [this, depth](const Move& a, const Move& b) {
            return scoreMoveForOrdering(a, depth) > scoreMoveForOrdering(b, depth);
        });
        moves.resize(MAX_MOVES);
    } else {
        // Ordonne tous les coups
        std::sort(moves.begin(), moves.end(), [this, depth](const Move& a, const Move& b) {
            return scoreMoveForOrdering(a, depth) > scoreMoveForOrdering(b, depth);
        });
    }

    return moves;
}

int AI::alphaBeta(int depth, int alpha, int beta, bool isMaximizing) {
    nodesSearched++;

    if (depth == 0 || isTimeUp()) {
        return evaluatePosition();
    }

    // Vérifie la transposition table
    uint64_t hash = hashPosition();
    if (transpositionTable.count(hash)) {
        TTEntry& entry = transpositionTable[hash];
        if (entry.depth >= depth) {
            if (entry.flag == 0) { // Exact
                return entry.score;
            } else if (entry.flag == 1) { // Alpha bound
                alpha = std::max(alpha, entry.score);
            } else { // Beta bound
                beta = std::min(beta, entry.score);
            }
            if (alpha >= beta) {
                return entry.score;
            }
        }
    }

    int currentPlayer = isMaximizing ? myPlayer : opponentPlayer;
    auto moves = generateOrderedMoves(depth);

    if (moves.empty()) {
        return evaluatePosition();
    }

    Move bestMove;
    int originalAlpha = alpha;

    if (isMaximizing) {
        int maxScore = std::numeric_limits<int>::min();

        for (const auto& move : moves) {
            board.makeMove(move.x, move.y, currentPlayer);

            // Vérifie victoire
            if (board.checkWin(move.x, move.y, currentPlayer)) {
                board.undoMove(move.x, move.y);

                // Sauvegarde dans TT
                TTEntry entry = {depth, 10000000 + depth, 0, move};
                transpositionTable[hash] = entry;

                return 10000000 + depth;
            }

            int score = alphaBeta(depth - 1, alpha, beta, false);
            board.undoMove(move.x, move.y);

            if (score > maxScore) {
                maxScore = score;
                bestMove = move;
            }

            alpha = std::max(alpha, score);

            if (beta <= alpha) {
                // Coupure beta - enregistre le killer move
                if (killerMoves[depth][0].x != move.x || killerMoves[depth][0].y != move.y) {
                    killerMoves[depth][1] = killerMoves[depth][0];
                    killerMoves[depth][0] = move;
                }
                history[move.x][move.y] += depth * depth;
                break;
            }
        }

        // Sauvegarde dans transposition table
        TTEntry entry;
        entry.depth = depth;
        entry.score = maxScore;
        entry.bestMove = bestMove;
        if (maxScore <= originalAlpha) {
            entry.flag = 1; // Alpha bound
        } else if (maxScore >= beta) {
            entry.flag = 2; // Beta bound
        } else {
            entry.flag = 0; // Exact
        }
        transpositionTable[hash] = entry;

        return maxScore;
    } else {
        int minScore = std::numeric_limits<int>::max();

        for (const auto& move : moves) {
            board.makeMove(move.x, move.y, currentPlayer);

            // Vérifie victoire
            if (board.checkWin(move.x, move.y, currentPlayer)) {
                board.undoMove(move.x, move.y);

                // Sauvegarde dans TT
                TTEntry entry = {depth, -10000000 - depth, 0, move};
                transpositionTable[hash] = entry;

                return -10000000 - depth;
            }

            int score = alphaBeta(depth - 1, alpha, beta, true);
            board.undoMove(move.x, move.y);

            if (score < minScore) {
                minScore = score;
                bestMove = move;
            }

            beta = std::min(beta, score);

            if (beta <= alpha) {
                // Coupure alpha - enregistre le killer move
                if (killerMoves[depth][0].x != move.x || killerMoves[depth][0].y != move.y) {
                    killerMoves[depth][1] = killerMoves[depth][0];
                    killerMoves[depth][0] = move;
                }
                history[move.x][move.y] += depth * depth;
                break;
            }
        }

        // Sauvegarde dans transposition table
        TTEntry entry;
        entry.depth = depth;
        entry.score = minScore;
        entry.bestMove = bestMove;
        if (minScore <= originalAlpha) {
            entry.flag = 1; // Alpha bound
        } else if (minScore >= beta) {
            entry.flag = 2; // Beta bound
        } else {
            entry.flag = 0; // Exact
        }
        transpositionTable[hash] = entry;

        return minScore;
    }
}
