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
        case_jouee.y--;
    }
    else if(sens_vertical & !invert)
    {
        case_jouee.y++;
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

bool Etat::est_terminal()
{
    return noeud_courant->terminal;
}