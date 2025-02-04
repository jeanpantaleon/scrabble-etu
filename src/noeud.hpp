#ifndef _NOEUD_HPP_
#define _NOEUD_HPP_

#include <vector>
#include "lettre.hpp"

class noeud
{
public:
    std::vector<noeud>* nSuivant;
    lettre val;
    bool terminal;

    noeud();
    noeud(bool terminal, lettre l);
    ~noeud();
};

#endif
