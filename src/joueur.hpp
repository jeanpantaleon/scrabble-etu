#ifndef _JOUEUR_HPP_
#define _JOUEUR_HPP_

#include <vector>

#include "lettre.hpp"
#include "sac_lettres.hpp"
#include "board.hpp"
#include "gaddag.hpp"
#include "etat.hpp"
#include "TasBin.tpp"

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
    void jouer(Board &board, Gaddag gaddag);
    Etat trouver_meilleur_coup(Board &board, Gaddag gaddag);
};

#endif