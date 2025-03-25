#ifndef _ETAT_HPP_
#define _ETAT_HPP_

#include <vector>
#include "joueur.hpp"
#include "noeud.hpp"
#include "position.hpp"

struct etat
{
    position case_jouée;
    position spot_init;
    std::vector<char> lettres_jouées;
    std::vector<lettre> lettre_a_jouer;
    noeud * noeud_courant;
    bool vertical;
    bool invert;
    int point;
    int mult;

    etat()
    {
        vertical = false;
        invert = false;
        point = 0;
        mult = 1;
        noeud_courant = nullptr;
    }

    etat(bool _vertical)
    {
        vertical = _vertical;
        invert = false;
        point = 0;
        mult = 1;
        noeud_courant = nullptr;
    }

    /* etat(const etat &other)
    {
        case_jouée = other.case_jouée;
        spot_init = other.spot_init;

        lettres_jouées = {};
        lettre_a_jouer = {};

        printf("bef");

        for(char lettre : other.lettres_jouées)
            lettres_jouées.push_back(lettre);
        for(lettre lettre : other.lettre_a_jouer)
            lettre_a_jouer.push_back(lettre);

        printf("bef");
        noeud_courant = other.noeud_courant;
        vertical = other.vertical;
        invert = other.invert;
        point = other.point;
        mult = other.mult;
    } */

    void avance()
    {
        if(vertical & invert)
        {
            case_jouée.y--;
        }
        else if(vertical & !invert)
        {
            case_jouée.y++;
        }
        else if(!vertical & invert)
        {
            case_jouée.x++;
        }
        else if(!vertical & !invert)
        {
            case_jouée.x--;
        }
    }

    position avance2()
    {
        if(vertical & invert)
        {
            return position(case_jouée.x, case_jouée.y - 1);
        }
        else if(vertical & !invert)
        {
            return position(case_jouée.x, case_jouée.y + 1);
        }
        else if(!vertical & invert)
        {
            return position(case_jouée.x - 1, case_jouée.y);
        }
        else if(!vertical & !invert)
        {
            return position(case_jouée.x + 1, case_jouée.y);
        }
    }

    bool dansDico(const gaddag &dico, lettre lettre, Bonus b)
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
    }

    bool estValide()
    {
        return noeud_courant->terminal;
    }
};
#endif