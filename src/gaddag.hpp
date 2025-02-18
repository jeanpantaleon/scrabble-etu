#include <string>

#include "noeud.hpp"
#include "lettre.hpp"

class gaddag
{
public:
    noeud * racine;
    gaddag(noeud*);
    ~gaddag();
    noeud rechercher(lettre);
    void inserer(std::string);
};