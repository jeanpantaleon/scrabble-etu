#include "etat.hpp"

Etat::Etat() :
    sens_vertical(false),
    invert(false),
    points(0),
    mult(1),
    noeud_courant(nullptr) 
{
}

Etat::Etat(bool _vertical) :
    sens_vertical(_vertical),
    invert(false),
    points(0),
    mult(1),
    noeud_courant(nullptr)
{
}

void Etat::avance()
{
    if(sens_vertical & invert)
    {
        case_jouee.y++;
    }
    else if(sens_vertical & !invert)
    {
        case_jouee.y--;
    }
    else if(!sens_vertical & invert)
    {
        case_jouee.x++;
    }
    else if(!sens_vertical & !invert)
    {
        case_jouee.x--;
    }
}

bool Etat::est_terminal() const
{
    return noeud_courant->terminal;
}

/**
 * @brief Fonction pour appliquer l'état sur un plateau
 * @param Board le plateau de jeu sur lequel appliquer le coup
 * @warning L'utilisateur de la fonction doit s'assurer que le coup est valide !
 */
void Etat::appliquer_etat(Board &board)
{
    bool plus_passe = false;
    int pos = 0;
    for(int i = 0; i < lettres_jouees.size(); i++)
    {
        if(lettres_jouees[i] == '+') {
            plus_passe = true;
            pos = i;
        } else {
            int offset = plus_passe ?
                            (i - pos) :
                            (-i);
            if(sens_vertical)
                board(spot_initial.y + offset, spot_initial.x).letter = lettres_jouees[i];
            else
                board(spot_initial.y, spot_initial.x + offset).letter = lettres_jouees[i];
        }
    }
}


void Etat::afficher_coup()
{
    printf("Ce coup va jouer le mot ");

    for(int j = 0; j < lettres_jouees.size(); j++)
    {
      std::cout << lettres_jouees[j];
    }

    printf(" et vaut %d points\n", points);
}

void Etat::update(char caractere, Noeud * position_gaddag, int mult)
{
    Points p;
    lettres_jouees.push_back(caractere);
    noeud_courant = position_gaddag;
    if(caractere == '+')
    {
        invert = true;
        case_jouee = spot_initial;
    }
    else
        points += (p.charToLettre(caractere).points * mult);
    avance();
}

Etat Etat::create_nouvel_etat(char caractere ,const Board &b, const Gaddag &gaddag)
{
    Noeud * noeud_tmp_gaddag;
    Spot sp = b(this->case_jouee.y, this->case_jouee.x);
    noeud_tmp_gaddag = gaddag.recherche_char(caractere, this->noeud_courant);
    if(noeud_tmp_gaddag)
    {
        Etat nouvel_etat = this;
        nouvel_etat.update(caractere, noeud_tmp_gaddag);
        return nouvel_etat;
    }
    return Etat();
}

Etat::operator bool()
{
    if(noeud_courant = nullptr)
    {
        return true;
    }
    return false;
}