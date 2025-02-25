#include <vector>
#include "joueur.hpp"
#include "noeud.hpp"

struct position {
    int x,y;

    position() {x=0;y=0;};
    position(int _x, int _y) : x(_x), y(_y) {};
};

struct etat
{
    position case_jouée;
    std::vector<char> lettres_jouées;
    std::vector<lettre> lettre_a_jouer;
    noeud * noeud_courant;
};
