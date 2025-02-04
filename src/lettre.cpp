#include "lettre.hpp"

lettre::lettre(char c, int p)
{
    caractere = c;
    points = p;
}

int lettre::prendrePoint()
{
    return points;
}
