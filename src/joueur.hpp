#ifndef _JOUEUR_HPP_
#define _JOUEUR_HPP_

#include <vector>

#include "lettre.hpp"
#include "sac_lettres.hpp"

class Joueur
{
private:
    int taille_chevalet;

public:
    std::vector<Lettre> chevalet;

    Joueur();
    Joueur(int taille_chevalet);
    ~Joueur();
    void piocher(SacDeLettres& sac);
};

#endif