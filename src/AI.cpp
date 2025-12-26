#include "../include/AI.hpp"
#include <algorithm>
#include <iostream>

AI::AI(Board& board, int myPlayer)
    : board(board), myPlayer(myPlayer), opponentPlayer(myPlayer == Board::PLAYER1 ? Board::PLAYER2 : Board::PLAYER1) {}

Move AI::getBestMove() {
    // Check si on peut gagner direct
    Move winMove = findWinningMove();
    if (winMove.isValid()) {
        std::cerr << "DEBUG: Winning move found at " << winMove.x << "," << winMove.y << std::endl;
        return winMove;
    }

    // Bloquer l'adversaire si il peut gagner
    Move blockMove = findBlockingMove();
    if (blockMove.isValid()) {
        std::cerr << "DEBUG: Blocking move found at " << blockMove.x << "," << blockMove.y << std::endl;
        return blockMove;
    }

    // Chercher un coup qui crée une menace
    Move threatMove = findThreatMove();
    if (threatMove.isValid()) {
        std::cerr << "DEBUG: Threat move found at " << threatMove.x << "," << threatMove.y << std::endl;
        return threatMove;
    }

    // Sinon on utilise minimax
    std::vector<Move> moves = board.getRelevantMoves();
    if (moves.empty()) {
        moves = board.getAvailableMoves();
    }
    if (moves.empty()) {
        return Move();
    }

    // Move ordering: trier par score
    std::vector<std::pair<int, Move>> scoredMoves;
    for (const Move& move : moves) {
        int score = evaluatePosition(move.x, move.y, myPlayer);
        scoredMoves.push_back({score, move});
    }
    std::sort(scoredMoves.begin(), scoredMoves.end(),
              [](const auto& a, const auto& b) { return a.first > b.first; });

    Move bestMove;
    int bestScore = std::numeric_limits<int>::min();

    std::cerr << "DEBUG: Evaluating " << scoredMoves.size() << " moves with minimax..." << std::endl;

    for (const auto& sm : scoredMoves) {
        const Move& move = sm.second;
        board.makeMove(move.x, move.y, myPlayer);
        int score = minimax(MAX_DEPTH - 1, std::numeric_limits<int>::min(),
                           std::numeric_limits<int>::max(), false);
        board.undoMove(move.x, move.y);

        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }
    }

    std::cerr << "DEBUG: Best move: " << bestMove.x << "," << bestMove.y
              << " (score: " << bestScore << ")" << std::endl;

    return bestMove;
}

int AI::minimax(int depth, int alpha, int beta, bool isMaximizing) {
    if (depth == 0) {
        return evaluateBoard();
    }

    std::vector<Move> moves = board.getRelevantMoves();
    if (moves.empty()) {
        return evaluateBoard();
    }

    if (isMaximizing) {
        int maxScore = std::numeric_limits<int>::min();
        for (const Move& move : moves) {
            board.makeMove(move.x, move.y, myPlayer);

            if (board.checkWin(move.x, move.y, myPlayer)) {
                board.undoMove(move.x, move.y);
                return WIN_SCORE + depth;
            }

            int score = minimax(depth - 1, alpha, beta, false);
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
        for (const Move& move : moves) {
            board.makeMove(move.x, move.y, opponentPlayer);

            if (board.checkWin(move.x, move.y, opponentPlayer)) {
                board.undoMove(move.x, move.y);
                return -WIN_SCORE - depth;
            }

            int score = minimax(depth - 1, alpha, beta, true);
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

Move AI::findWinningMove() {
    std::vector<Move> moves = board.getRelevantMoves();
    for (const Move& move : moves) {
        board.makeMove(move.x, move.y, myPlayer);
        bool wins = board.checkWin(move.x, move.y, myPlayer);
        board.undoMove(move.x, move.y);
        if (wins) {
            return move;
        }
    }
    return Move();
}

Move AI::findBlockingMove() {
    std::vector<Move> moves = board.getRelevantMoves();
    for (const Move& move : moves) {
        board.makeMove(move.x, move.y, opponentPlayer);
        bool opponentWins = board.checkWin(move.x, move.y, opponentPlayer);
        board.undoMove(move.x, move.y);
        if (opponentWins) {
            return move;
        }
    }
    return Move();
}

Move AI::findThreatMove() {
    std::vector<Move> moves = board.getRelevantMoves();
    int bestScore = 0;
    Move bestMove;
    for (const Move& move : moves) {
        int score = evaluatePosition(move.x, move.y, myPlayer);
        if (score > bestScore && score > 10000) {
            bestScore = score;
            bestMove = move;
        }
    }
    return bestMove;
}

int AI::evaluateBoard() {
    int score = 0;
    for (int y = 0; y < Board::SIZE; y++) {
        for (int x = 0; x < Board::SIZE; x++) {
            if (board.getCell(x, y) == myPlayer) {
                score += evaluatePosition(x, y, myPlayer);
            } else if (board.getCell(x, y) == opponentPlayer) {
                score -= evaluatePosition(x, y, opponentPlayer);
            }
        }
    }
    return score;
}

int AI::evaluatePosition(int x, int y, int player) {
    int score = 0;
    int dx[] = {1, 0, 1, 1};
    int dy[] = {0, 1, 1, -1};
    int threats = 0;

    for (int dir = 0; dir < 4; dir++) {
        int openEnds = 0;
        int count = countPattern(x, y, dx[dir], dy[dir], player, openEnds);
        int lineScore = evaluateLine(count, openEnds);
        score += lineScore;

        // Compter les menaces (3 ouvert ou 4)
        if ((count == 3 && openEnds == 2) || count == 4) {
            threats++;
        }
    }

    // Double menace = très dangereux
    if (threats >= 2) {
        score += 50000;
    }
    return score;
}

int AI::countPattern(int x, int y, int dx, int dy, int player, int& openEnds) {
    int count = 1;
    openEnds = 0;

    // Direction positive
    int nx = x + dx;
    int ny = y + dy;
    while (nx >= 0 && nx < Board::SIZE && ny >= 0 && ny < Board::SIZE) {
        if (board.getCell(nx, ny) == player) {
            count++;
            nx += dx;
            ny += dy;
        } else {
            if (board.getCell(nx, ny) == Board::EMPTY) {
                openEnds++;
            }
            break;
        }
    }

    // Direction negative
    nx = x - dx;
    ny = y - dy;
    while (nx >= 0 && nx < Board::SIZE && ny >= 0 && ny < Board::SIZE) {
        if (board.getCell(nx, ny) == player) {
            count++;
            nx -= dx;
            ny -= dy;
        } else {
            if (board.getCell(nx, ny) == Board::EMPTY) {
                openEnds++;
            }
            break;
        }
    }

    return count;
}

int AI::evaluateLine(int count, int openEnds) {
    if (count >= 5) {
        return WIN_SCORE;
    }
    if (openEnds == 0) {
        return 0;
    }

    switch (count) {
        case 4:
            return openEnds == 2 ? 100000 : 15000;
        case 3:
            return openEnds == 2 ? 15000 : 2000;
        case 2:
            return openEnds == 2 ? 800 : 150;
        case 1:
            return openEnds == 2 ? 15 : 2;
        default:
            return 0;
    }
}
