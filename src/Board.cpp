#include "../include/Board.hpp"
#include <iostream>

Board::Board() : grid(SIZE, std::vector<int>(SIZE, EMPTY)), moveCount(0) {}

void Board::reset() {
    for (auto& row : grid) {
        for (auto& cell : row) {
            cell = EMPTY;
        }
    }
    moveCount = 0;
}

bool Board::isValidMove(int x, int y) const {
    return x >= 0 && x < SIZE && y >= 0 && y < SIZE && grid[y][x] == EMPTY;
}

void Board::makeMove(int x, int y, int player) {
    if (isValidMove(x, y)) {
        grid[y][x] = player;
        moveCount++;
    }
}

void Board::setCell(int x, int y, int player) {
    // Force placement without checking if cell is empty (for BOARD command)
    if (x >= 0 && x < SIZE && y >= 0 && y < SIZE) {
        if (grid[y][x] == EMPTY) {
            moveCount++;
        }
        grid[y][x] = player;
    }
}

void Board::undoMove(int x, int y) {
    if (x >= 0 && x < SIZE && y >= 0 && y < SIZE && grid[y][x] != EMPTY) {
        grid[y][x] = EMPTY;
        moveCount--;
    }
}

int Board::getCell(int x, int y) const {
    if (x >= 0 && x < SIZE && y >= 0 && y < SIZE) {
        return grid[y][x];
    }
    return -1;
}

bool Board::checkWin(int x, int y, int player) const {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) return false;

    // 4 directions
    int dx[] = {1, 0, 1, 1};
    int dy[] = {0, 1, 1, -1};

    for (int dir = 0; dir < 4; dir++) {
        int count = 1;
        count += countDirection(x, y, dx[dir], dy[dir], player);
        count += countDirection(x, y, -dx[dir], -dy[dir], player);
        if (count >= 5) {
            return true;
        }
    }
    return false;
}

int Board::countDirection(int x, int y, int dx, int dy, int player) const {
    int count = 0;
    int nx = x + dx;
    int ny = y + dy;

    while (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE && grid[ny][nx] == player) {
        count++;
        nx += dx;
        ny += dy;
    }

    return count;
}

bool Board::isFull() const {
    return moveCount >= SIZE * SIZE;
}

std::vector<Move> Board::getAvailableMoves() const {
    std::vector<Move> moves;
    for (int y = 0; y < SIZE; y++) {
        for (int x = 0; x < SIZE; x++) {
            if (grid[y][x] == EMPTY) {
                moves.push_back(Move(x, y));
            }
        }
    }
    return moves;
}

std::vector<Move> Board::getRelevantMoves() const {
    std::vector<Move> moves;
    if (moveCount == 0) {
        moves.push_back(Move(SIZE / 2, SIZE / 2));
        return moves;
    }

    // Cases proches des pierres existantes
    std::vector<std::vector<bool>> relevant(SIZE, std::vector<bool>(SIZE, false));
    for (int y = 0; y < SIZE; y++) {
        for (int x = 0; x < SIZE; x++) {
            if (grid[y][x] != EMPTY) {
                for (int dy = -2; dy <= 2; dy++) {
                    for (int dx = -2; dx <= 2; dx++) {
                        int nx = x + dx;
                        int ny = y + dy;
                        if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE && grid[ny][nx] == EMPTY) {
                            relevant[ny][nx] = true;
                        }
                    }
                }
            }
        }
    }
    for (int y = 0; y < SIZE; y++) {
        for (int x = 0; x < SIZE; x++) {
            if (relevant[y][x]) {
                moves.push_back(Move(x, y));
            }
        }
    }
    return moves;
}

void Board::display() const {
    std::cerr << "   ";
    for (int x = 0; x < SIZE; x++) {
        std::cerr << x % 10 << " ";
    }
    std::cerr << std::endl;

    for (int y = 0; y < SIZE; y++) {
        std::cerr << (y < 10 ? " " : "") << y << " ";
        for (int x = 0; x < SIZE; x++) {
            char c = '.';
            if (grid[y][x] == PLAYER1) c = 'X';
            else if (grid[y][x] == PLAYER2) c = 'O';
            std::cerr << c << " ";
        }
        std::cerr << std::endl;
    }
}
