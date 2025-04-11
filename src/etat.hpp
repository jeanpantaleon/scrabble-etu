#ifndef _ETAT_HPP_
#define _ETAT_HPP_

#include <vector>
#include "gaddag.hpp"
#include "noeud.hpp"
#include "position.hpp"
#include "board.hpp"
#include "points.hpp"

enum orientation { vertical = true, horizontal = false };

inline orientation operator!(orientation o2) {
    if(o2 == vertical)
        return horizontal;
    else
        return vertical;
}

struct Etat
{
    Position case_jouee;
    Position spot_initial;
    std::vector<char> lettres_jouees;
    std::vector<Lettre> lettres_restantes;
    Noeud * noeud_courant;
    orientation sens;
    bool invert;
    int points;
    int mult;


    Etat();
    Etat(orientation sens);

    bool avance();
    bool est_terminal() const;
    void appliquer_etat(Board &board);
    void afficher_coup();
    bool update(Lettre lettre, Noeud * position_gaddag, int mult = 1);
    Etat create_nouvel_etat(Lettre lettre, const Gaddag &gaddag, const Board &b) const;
    Etat create_nouvel_etat(const Gaddag &gaddag, const Board &b) const;
    operator bool();
    bool operator <(const Etat &e1);
    bool operator >(const Etat &e1);
    bool operator <=(const Etat &e1);
    bool operator >=(const Etat &e1);
    // void operator= (const Etat &e2);

    /* bool dansDico(const gaddag &dico, lettre lettre, Bonus b)
    {
        noeud * noeud_temp = nullptr;
        noeud_temp = dico.recherche_char(lettre.caractere, noeud_courant);
        if(noeud_temp)
        {
            noeud_courant = noeud_temp;
            if(lettre.caractere == '+')
            {
                lettres_jouées.push_back('+');
                invert = true;
                case_jouée = spot_init;
            }
            else
            {
                lettres_jouées.push_back(lettre.caractere);
                // std::cout << "lettre : " << lettre.caractere << " , point : " << lettre.points << " , mult : " << int(b.letter_factor) << std::endl;
                point += (lettre.points * b.letter_factor); //b.apply_letter(lettre.points);
                avance();
            }
            if(b.word_factor > 1)
                mult += b.word_factor;
            return true;
        }
        return false;
    } */



};
#endif