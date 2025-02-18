#include "lettre.hpp"

lettre::lettre(char c, int p)
{
    caractere = c;
    points = p;
}

lettre::lettre()
{
    
}


int lettre::prendrePoint()
{
    return points;
}

bool lettre::operator==(const lettre& l)
{
    return this->caractere == l.caractere;
}

lettre& lettre::operator=(const lettre& l)
{
    this->caractere = l.caractere;
    this->points = l.points;
    return *this;
}
