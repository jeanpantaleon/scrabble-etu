#include <vector>
#include "joueur.hpp"
#include "noeud.hpp"
#include "position.hpp"

struct etat
{
    position case_jouée;
    std::vector<char> lettres_jouées;
    std::vector<lettre> lettre_a_jouer;
    noeud * noeud_courant;
};