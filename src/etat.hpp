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