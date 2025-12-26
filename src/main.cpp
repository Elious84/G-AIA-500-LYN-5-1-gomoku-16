#include "../include/Board.hpp"
#include "../include/Protocol.hpp"
#include <iostream>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.setf(std::ios::unitbuf);

    Board board;
    Protocol protocol(board);
    std::cerr << "Gomoku AI started" << std::endl;
    protocol.run();
    return 0;
}
