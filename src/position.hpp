#ifndef POSITION_HPP
#define POSITION_HPP

struct position {
    int x, y;

    position() : x(0), y(0) {};
    position(int _x, int _y) : x(_x), y(_y) {};
};

#endif