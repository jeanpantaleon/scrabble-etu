#ifndef POSITION_HPP
#define POSITION_HPP

enum orientation { vertical = true, horizontal = false };

inline orientation operator!(orientation o2) {
    if(o2 == vertical)
        return horizontal;
    else
        return vertical;
}

struct Position {
    int x, y;

    Position() : x(0), y(0) {};
    Position(int _x, int _y) : x(_x), y(_y) {};
};

#endif