#include <string>

#include "noeud.hpp"
#include "lettre.hpp"

class gaddag
{
public:
    noeud * racine;
    gaddag();
    ~gaddag();
    bool rechercher(std::string);
    void inserer(std::string);
    void inserVariation(std::string m);
    noeud * recherche_char(char c, noeud * courant) const;
    noeud * insererChar(char mot, noeud * courant, bool terminal);
    int chargerDict(std::string chemin);
};