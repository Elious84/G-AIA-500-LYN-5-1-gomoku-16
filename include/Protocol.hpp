#ifndef PROTOCOL_HPP
#define PROTOCOL_HPP

#include <string>
#include <iostream>
#include "Board.hpp"
#include "Move.hpp"

class Protocol {
private:
    Board& board;
    std::string brainName;
    int currentPlayer;

public:
    Protocol(Board& board);
    void run();

private:
    void handleStart(int size);
    void handleTurn(const std::string& coords);
    void handleBegin();
    void handleBoard();
    void handleInfo(const std::string& key, const std::string& value);
    void handleAbout();
    void handleEnd();

    Move parseCoords(const std::string& coords);
    void sendMove(const Move& move);
    void log(const std::string& message);
};

#endif
