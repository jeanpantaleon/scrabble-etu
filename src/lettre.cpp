#include "lettre.hpp"

Lettre::Lettre(char c, int p)
{
    caractere = c;
    points = p;
}

Lettre::Lettre()
{
    
}


int Lettre::prendrePoint()
{
    return points;
}

bool Lettre::operator==(const Lettre& l)
{
    return this->caractere == l.caractere;
}

Lettre& Lettre::operator=(const Lettre& l)
{
    this->caractere = l.caractere;
    this->points = l.points;
    return *this;
}
