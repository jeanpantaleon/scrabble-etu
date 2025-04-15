#ifndef _JOUEUR_AUTO_HPP_
#define _JOUEUR_AUTO_HPP_

#include <vector>

#include "lettre.hpp"
#include "sac_lettres.hpp"
#include "board.hpp"
#include "gaddag.hpp"
#include "etat.hpp"
#include "TasBin.tpp"
#include "difficulte.hpp"

#include "joueur.hpp"

class JoueurAuto : public Joueur {
public:
    JoueurAuto() : type_difficulte(difficile), Joueur() {};
    JoueurAuto(int taille_chevalet, difficulte _difficulte) : Joueur(taille_chevalet), type_difficulte(_difficulte) {};
    ~JoueurAuto();
    bool jouer(Board &board, Gaddag gaddag);
    int tourSauter = 0;
    difficulte type_difficulte;
    Etat trouver_meilleur_coup(Board &board, Gaddag gaddag);
    Etat coup_avec_difficulter(TasBin<Etat> &etats_finaux, difficulte portion_ou_piocher);
};

#endif