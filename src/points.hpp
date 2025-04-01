#ifndef _POINTS_HPP_
#define _POINTS_HPP_

#include <vector>
#include "lettre.hpp"

struct Points
{
    std::vector<Lettre> lettre_point;

    Points()
    {
        lettre_point.push_back(Lettre('A',1));
        lettre_point.push_back(Lettre('B',3));
        lettre_point.push_back(Lettre('C',3));
        lettre_point.push_back(Lettre('D',2));
        lettre_point.push_back(Lettre('E',1));
        lettre_point.push_back(Lettre('F',4));
        lettre_point.push_back(Lettre('G',2));
        lettre_point.push_back(Lettre('H',4));
        lettre_point.push_back(Lettre('I',1));
        lettre_point.push_back(Lettre('J',8));
        lettre_point.push_back(Lettre('K',10));
        lettre_point.push_back(Lettre('L',1));
        lettre_point.push_back(Lettre('M',2));
        lettre_point.push_back(Lettre('N',1));
        lettre_point.push_back(Lettre('O',1));
        lettre_point.push_back(Lettre('P',3));
        lettre_point.push_back(Lettre('Q',8));
        lettre_point.push_back(Lettre('R',1));
        lettre_point.push_back(Lettre('S',1));
        lettre_point.push_back(Lettre('T',1));
        lettre_point.push_back(Lettre('U',1));
        lettre_point.push_back(Lettre('V',4));
        lettre_point.push_back(Lettre('W',10));
        lettre_point.push_back(Lettre('X',10));
        lettre_point.push_back(Lettre('Y',10));
        lettre_point.push_back(Lettre('Z',10));
    }

    Lettre charToLettre(char c)
    {
        return lettre_point[c-'A'];
    }
};

#endif