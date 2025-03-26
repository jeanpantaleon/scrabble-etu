#ifndef _GADDAG_HPP_
#define _GADDAG_HPP_

#include <string>

#include "noeud.hpp"
#include "lettre.hpp"

class Gaddag
{
public:
    Noeud * racine;
    
    Gaddag();
    ~Gaddag();

    bool rechercher(std::string);
    void inserer(std::string);
    void inserVariation(std::string m);
    Noeud * recherche_char(char c, Noeud * courant) const;
    Noeud * insererChar(char mot, Noeud * courant, bool terminal);
    int chargerDict(std::string chemin);
};

#endif