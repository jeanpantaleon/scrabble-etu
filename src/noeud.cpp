#include "noeud.hpp"

Noeud::Noeud() :
    terminal(false)
{
}

Noeud::Noeud(bool _terminal, char l) :
    valeur(l),
    terminal(_terminal)
{
}

Noeud::~Noeud()
{
}