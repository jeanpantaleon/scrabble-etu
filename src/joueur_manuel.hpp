#ifndef _JOUEUR_MANUEL_HPP_
#define _JOUEUR_MANUEL_HPP_

#include <vector>

#include "lettre.hpp"
#include "sac_lettres.hpp"
#include "board.hpp"
#include "gaddag.hpp"
#include "etat.hpp"

#include "joueur.hpp"

class JoueurManuel : public Joueur {
public:
    bool jouer(Board &board, Gaddag gaddag);
};

#endif