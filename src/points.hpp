#ifndef _POINTS_HPP_
#define _POINTS_HPP_

#include <vector>
#include "lettre.hpp"

struct points
{
    std::vector<lettre> lettre_point;

    points()
    {
        lettre_point.push_back(lettre('A',1));
        lettre_point.push_back(lettre('B',3));
        lettre_point.push_back(lettre('C',3));
        lettre_point.push_back(lettre('D',2));
        lettre_point.push_back(lettre('E',1));
        lettre_point.push_back(lettre('F',4));
        lettre_point.push_back(lettre('G',2));
        lettre_point.push_back(lettre('H',4));
        lettre_point.push_back(lettre('I',1));
        lettre_point.push_back(lettre('J',8));
        lettre_point.push_back(lettre('K',10));
        lettre_point.push_back(lettre('L',1));
        lettre_point.push_back(lettre('M',2));
        lettre_point.push_back(lettre('N',1));
        lettre_point.push_back(lettre('O',1));
        lettre_point.push_back(lettre('P',3));
        lettre_point.push_back(lettre('Q',8));
        lettre_point.push_back(lettre('R',1));
        lettre_point.push_back(lettre('S',1));
        lettre_point.push_back(lettre('T',1));
        lettre_point.push_back(lettre('U',1));
        lettre_point.push_back(lettre('V',4));
        lettre_point.push_back(lettre('W',10));
        lettre_point.push_back(lettre('X',10));
        lettre_point.push_back(lettre('Y',10));
        lettre_point.push_back(lettre('Z',10));
    }

    lettre charToLettre(char c)
    {
        return lettre_point[c-'A'];
    }
};

#endif