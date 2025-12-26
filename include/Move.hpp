#ifndef MOVE_HPP
#define MOVE_HPP

struct Move {
    int x;
    int y;

    Move() : x(-1), y(-1) {}
    Move(int x, int y) : x(x), y(y) {}

    bool isValid() const {
        return x >= 0 && y >= 0;
    }
};

#endif // MOVE_HPP
