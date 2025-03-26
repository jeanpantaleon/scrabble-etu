#ifndef _NOEUD_HPP_
#define _NOEUD_HPP_

#include <vector>
#include "lettre.hpp"

class Noeud
{
public:
    std::vector<Noeud*> noeuds_suivants;
    char valeur;
    bool terminal;

    Noeud();
    Noeud(bool terminal, char l);
    ~Noeud();
};

#endif
