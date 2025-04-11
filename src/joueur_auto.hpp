#ifndef _JOUEUR_AUTO_HPP_
#define _JOUEUR_AUTO_HPP_

#include <vector>

#include "lettre.hpp"
#include "sac_lettres.hpp"
#include "board.hpp"
#include "gaddag.hpp"
#include "etat.hpp"
#include "TasBin.tpp"

#include "joueur.hpp"

class JoueurAuto : public Joueur {
public:
    JoueurAuto() : Joueur() {};
    JoueurAuto(int taille_chevalet) : Joueur(taille_chevalet) {};
    ~JoueurAuto();
    void jouer(Board &board, Gaddag gaddag);
    Etat trouver_meilleur_coup(Board &board, Gaddag gaddag);
};

#endif