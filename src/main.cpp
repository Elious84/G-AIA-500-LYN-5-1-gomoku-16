#include "../include/Board.hpp"
#include "../include/Protocol.hpp"
#include <iostream>

int main() {
    std::cin.tie(nullptr);
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    Board board;
    Protocol protocol(board);
    std::cerr << "Gomoku AI started" << std::endl;
    protocol.run();
    return 0;
}
