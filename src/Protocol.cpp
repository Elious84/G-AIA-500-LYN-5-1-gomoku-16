#include "../include/Protocol.hpp"
#include "../include/AI.hpp"
#include <sstream>
#include <cstdlib>

Protocol::Protocol(Board& board) : board(board), brainName("GomokuAI"), currentPlayer(Board::PLAYER1) {}

void Protocol::run() {
    std::string line;

    while (std::getline(std::cin, line)) {
        log("Received: " + line);

        std::istringstream iss(line);
        std::string command;
        iss >> command;

        if (command == "START") {
            int size;
            iss >> size;
            handleStart(size);
        }
        else if (command == "TURN") {
            std::string coords;
            iss >> coords;
            handleTurn(coords);
        }
        else if (command == "BEGIN") {
            handleBegin();
        }
        else if (command == "BOARD") {
            handleBoard();
        }
        else if (command == "INFO") {
            std::string key, value;
            iss >> key >> value;
            handleInfo(key, value);
        }
        else if (command == "ABOUT") {
            handleAbout();
        }
        else if (command == "END") {
            handleEnd();
        }
        else {
            log("Unknown command: " + command);
        }
    }
}

void Protocol::handleStart(int size) {
    if (size != Board::SIZE) {
        log("ERROR: Unsupported board size");
        std::cout << "ERROR unsupported size" << std::endl;
        return;
    }

    board.reset();
    std::cout << "OK" << std::endl;
}

void Protocol::handleTurn(const std::string& coords) {
    Move opponentMove = parseCoords(coords);
    if (!opponentMove.isValid() || !board.isValidMove(opponentMove.x, opponentMove.y)) {
        log("ERROR: Invalid opponent move");
        return;
    }

    board.makeMove(opponentMove.x, opponentMove.y, Board::PLAYER2);

    try {
        AI ai(board, Board::PLAYER1);
        Move myMove = ai.getBestMove();
        if (!myMove.isValid()) {
            log("ERROR: No valid move found");
            return;
        }

        board.makeMove(myMove.x, myMove.y, Board::PLAYER1);
        sendMove(myMove);
    } catch (const std::exception& e) {
        log("ERROR: Exception in AI: " + std::string(e.what()));
    } catch (...) {
        log("ERROR: Unknown exception in AI");
    }
}

void Protocol::handleBegin() {
    board.reset();
    Move myMove(Board::SIZE / 2, Board::SIZE / 2);
    board.makeMove(myMove.x, myMove.y, Board::PLAYER1);
    sendMove(myMove);
}

void Protocol::handleBoard() {
    std::string line;
    board.reset();
    while (std::getline(std::cin, line)) {
        log("Board line: " + line);
        if (line == "DONE") {
            break;
        }
        std::istringstream iss(line);
        int x, y, field;
        char comma;
        if (iss >> x >> comma >> y >> comma >> field) {
            if (board.isValidMove(x, y)) {
                int player = (field == 1) ? Board::PLAYER1 : Board::PLAYER2;
                board.makeMove(x, y, player);
            }
        }
    }

    std::cout << "OK" << std::endl;

    try {
        AI ai(board, Board::PLAYER1);
        Move myMove = ai.getBestMove();
        if (myMove.isValid()) {
            board.makeMove(myMove.x, myMove.y, Board::PLAYER1);
            sendMove(myMove);
        } else {
            log("ERROR: AI returned invalid move");
        }
    } catch (const std::exception& e) {
        log("ERROR: Exception in AI: " + std::string(e.what()));
    } catch (...) {
        log("ERROR: Unknown exception in AI");
    }
}

void Protocol::handleInfo(const std::string& key, const std::string& value) {
    log("INFO: " + key + " = " + value);
}

void Protocol::handleAbout() {
    std::cout << "name=\"" << brainName << "\",version=\"1.0\",author=\"Epitech\",country=\"FR\"" << std::endl;
}

void Protocol::handleEnd() {
    log("Game ended");
    exit(0);
}

Move Protocol::parseCoords(const std::string& coords) {
    std::istringstream iss(coords);
    int x, y;
    char comma;
    if (iss >> x >> comma >> y) {
        return Move(x, y);
    }
    return Move();
}

void Protocol::sendMove(const Move& move) {
    std::cout << move.x << "," << move.y << std::endl;
    log("Sent move: " + std::to_string(move.x) + "," + std::to_string(move.y));
}

void Protocol::log(const std::string& message) {
    std::cerr << "LOG: " << message << std::endl;
}
