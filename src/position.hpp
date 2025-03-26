#ifndef POSITION_HPP
#define POSITION_HPP

struct Position {
    int x, y;

    Position() : x(0), y(0) {};
    Position(int _x, int _y) : x(_x), y(_y) {};
};

#endif