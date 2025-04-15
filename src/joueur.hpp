#ifndef _JOUEUR_HPP_
#define _JOUEUR_HPP_

#include <vector>

#include "lettre.hpp"
#include "sac_lettres.hpp"
#include "board.hpp"
#include "gaddag.hpp"
#include "etat.hpp"
#include "tas_binaire.tpp"

class Joueur {
private:

public:
    std::vector<Lettre> chevalet;
    int taille_chevalet;
    bool peuxJouer = true;

    Joueur();
    Joueur(int taille_chevalet);
    ~Joueur();
    void piocher(SacDeLettres& sac);
    virtual bool jouer(Board &board, Gaddag gaddag) = 0;

    void afficherChevalet() const ;
};

bool toutLeMondePeuxJouer(std::vector<Joueur *> tabJoueur);

#endif